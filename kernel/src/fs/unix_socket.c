#include <abi/errno.h>
#include <abi/socket.h>
#include <abi/time.h>
#include <fs/unix_socket.h>
#include <mm/heap.h>
#include <mm/memory.h>
#include <multitasking/proc.h>
#include <multitasking/sched.h>
#include <multitasking/thread.h>

#define UNIX_SOCKET_COUNT 64
#define UNIX_SOCKET_BACKLOG 16
#define UNIX_SOCKET_BUFFER_SIZE 8192
#define FD_SETSIZE_KERNEL 1024
#define FD_WORD_BITS 64
#define FD_WORD_COUNT (FD_SETSIZE_KERNEL / FD_WORD_BITS)
#define SELECT_POLL_NS 10000000LL

typedef struct unix_socket {
    int used;
    int listening;
    int bound;
    int peer;
    int peer_closed;
    int backlog;
    int accept_head;
    int accept_count;
    int accept_queue[UNIX_SOCKET_BACKLOG];
    size_t read_head;
    size_t read_count;
    unsigned char buffer[UNIX_SOCKET_BUFFER_SIZE];
    char path[sizeof(((struct eucalypt_sockaddr_un *)0)->sun_path)];
    vfs_node_t *node;
    struct tcb *read_waiter;
    struct tcb *write_waiter;
    struct tcb *accept_waiter;
} unix_socket_t;

static unix_socket_t sockets[UNIX_SOCKET_COUNT];

extern int sys_nanosleep(const struct timespec *req, struct timespec *rem);

static void
wake_waiter(struct tcb **waiter)
{
    if (*waiter) {
        struct tcb *thread = *waiter;
        *waiter = NULL;
        unblock(thread);
    }
}

static unix_socket_t *
socket_from_fd(int fd)
{
    struct pcb *proc = sched_current_proc();
    if (!proc || fd < 0 || fd >= MAX_FDS || !proc->fd_table[fd] ||
            !proc->fd_table[fd]->node ||
            proc->fd_table[fd]->node->type != VFS_NODE_SOCKET) {
        errno = EBADF;
        return NULL;
    }

    unix_socket_t *sock = proc->fd_table[fd]->node->priv;
    if (!sock || !sock->used) {
        errno = EBADF;
        return NULL;
    }
    return sock;
}

static int
allocate_fd(vfs_node_t *node)
{
    struct pcb *proc = sched_current_proc();
    if (!proc) {
        errno = EBADF;
        return -1;
    }

    for (int fd = 0; fd < MAX_FDS; fd++) {
        if (proc->fd_table[fd])
            continue;

        vfs_file_t *file = vfs_file_create(node, O_RDWR);
        if (!file)
            return -1;
        proc->fd_table[fd] = file;
        return fd;
    }

    errno = EMFILE;
    return -1;
}

static unix_socket_t *
allocate_socket(void)
{
    for (size_t i = 0; i < UNIX_SOCKET_COUNT; i++) {
        if (!sockets[i].used) {
            unix_socket_t *sock = &sockets[i];
            memset(sock, 0, sizeof(*sock));
            sock->used = 1;
            sock->peer = -1;
            sock->accept_head = 0;
            sock->backlog = 1;
            return sock;
        }
    }

    errno = ENFILE;
    return NULL;
}

static int
socket_index(const unix_socket_t *sock)
{
    return (int)(sock - sockets);
}

static void
release_socket(unix_socket_t *sock)
{
    if (!sock || !sock->used)
        return;

    int peer_index = sock->peer;
    sock->peer = -1;
    if (peer_index >= 0 && peer_index < UNIX_SOCKET_COUNT) {
        unix_socket_t *peer = &sockets[peer_index];
        if (peer->used && peer->peer == socket_index(sock)) {
            peer->peer = -1;
            peer->peer_closed = 1;
            wake_waiter(&peer->read_waiter);
            wake_waiter(&peer->write_waiter);
        }
    }

    while (sock->accept_count > 0) {
        int child_index = sock->accept_queue[sock->accept_head];
        sock->accept_head = (sock->accept_head + 1) % UNIX_SOCKET_BACKLOG;
        sock->accept_count--;
        if (child_index >= 0 && child_index < UNIX_SOCKET_COUNT)
            release_socket(&sockets[child_index]);
    }
    wake_waiter(&sock->accept_waiter);

    if (sock->node) {
        sock->node->priv = NULL;
        kfree(sock->node);
        sock->node = NULL;
    }
    sock->used = 0;
}

static ssize_t
socket_read(vfs_node_t *node, void *buf, size_t count, off_t offset)
{
    (void)offset;
    unix_socket_t *sock = node->priv;
    if (!sock || !sock->used || sock->listening) {
        errno = EINVAL;
        return -1;
    }

    while (sock->read_count == 0) {
        if (sock->peer_closed)
            return 0;
        sock->read_waiter = current_tcb;
        block_current();
    }

    size_t amount = count < sock->read_count ? count : sock->read_count;
    size_t first = UNIX_SOCKET_BUFFER_SIZE - sock->read_head;
    if (first > amount)
        first = amount;
    memcpy(buf, sock->buffer + sock->read_head, first);
    if (amount > first)
        memcpy((unsigned char *)buf + first, sock->buffer, amount - first);
    sock->read_head = (sock->read_head + amount) % UNIX_SOCKET_BUFFER_SIZE;
    sock->read_count -= amount;

    if (sock->peer >= 0 && sockets[sock->peer].used)
        wake_waiter(&sockets[sock->peer].write_waiter);
    return (ssize_t)amount;
}

static ssize_t
socket_read_nonblocking(vfs_node_t *node, void *buf, size_t count, off_t offset)
{
    (void)offset;
    unix_socket_t *sock = node->priv;
    if (!sock || !sock->used || sock->listening) {
        errno = EINVAL;
        return -1;
    }
    if (sock->read_count == 0) {
        if (sock->peer_closed)
            return 0;
        errno = EAGAIN;
        return -1;
    }

    size_t amount = count < sock->read_count ? count : sock->read_count;
    size_t first = UNIX_SOCKET_BUFFER_SIZE - sock->read_head;
    if (first > amount)
        first = amount;
    memcpy(buf, sock->buffer + sock->read_head, first);
    if (amount > first)
        memcpy((unsigned char *)buf + first, sock->buffer, amount - first);
    sock->read_head = (sock->read_head + amount) % UNIX_SOCKET_BUFFER_SIZE;
    sock->read_count -= amount;
    if (sock->peer >= 0 && sockets[sock->peer].used)
        wake_waiter(&sockets[sock->peer].write_waiter);
    return (ssize_t)amount;
}

static ssize_t
socket_write(vfs_node_t *node, const void *buf, size_t count, off_t offset)
{
    (void)offset;
    unix_socket_t *sock = node->priv;
    if (!sock || !sock->used || sock->listening) {
        errno = EINVAL;
        return -1;
    }

    size_t written = 0;
    while (written < count) {
        if (sock->peer < 0 || !sockets[sock->peer].used ||
                sockets[sock->peer].peer_closed) {
            errno = EPIPE;
            return written ? (ssize_t)written : -1;
        }

        unix_socket_t *peer = &sockets[sock->peer];
        size_t available = UNIX_SOCKET_BUFFER_SIZE - peer->read_count;
        if (available == 0) {
            sock->write_waiter = current_tcb;
            block_current();
            continue;
        }

        size_t amount = count - written;
        if (amount > available)
            amount = available;
        size_t tail = (peer->read_head + peer->read_count) %
                      UNIX_SOCKET_BUFFER_SIZE;
        size_t first = UNIX_SOCKET_BUFFER_SIZE - tail;
        if (first > amount)
            first = amount;
        memcpy(peer->buffer + tail, (const unsigned char *)buf + written, first);
        if (amount > first)
            memcpy(peer->buffer, (const unsigned char *)buf + written + first,
                   amount - first);
        peer->read_count += amount;
        written += amount;
        wake_waiter(&peer->read_waiter);
    }

    return (ssize_t)written;
}

static vfs_node_ops_t socket_node_ops = {
    .read = socket_read,
    .write = socket_write,
    .read_nb = socket_read_nonblocking,
};

int
unix_socket_create(int family, int type, int protocol)
{
    if (family != AF_UNIX) {
        errno = EAFNOSUPPORT;
        return -1;
    }
    if (type != SOCK_STREAM || protocol != 0) {
        errno = EPROTONOSUPPORT;
        return -1;
    }

    unix_socket_t *sock = allocate_socket();
    if (!sock)
        return -1;

    vfs_node_t *node = vfs_node_alloc("unix-socket", VFS_NODE_SOCKET);
    if (!node) {
        sock->used = 0;
        return -1;
    }
    node->mode = S_IFSOCK | 0777;
    node->ops = &socket_node_ops;
    node->priv = sock;
    sock->node = node;

    int fd = allocate_fd(node);
    if (fd < 0) {
        node->priv = NULL;
        kfree(node);
        sock->node = NULL;
        sock->used = 0;
    }
    return fd;
}

static int
get_socket_address(const void *address, size_t address_length,
                   char path[108])
{
    const size_t path_offset = offsetof(struct eucalypt_sockaddr_un, sun_path);
    if (!address || address_length <= path_offset ||
            address_length > sizeof(struct eucalypt_sockaddr_un)) {
        errno = EINVAL;
        return -1;
    }

    const struct eucalypt_sockaddr_un *un =
        (const struct eucalypt_sockaddr_un *)address;
    if (un->sun_family != AF_UNIX || un->sun_path[0] == '\0') {
        errno = EINVAL;
        return -1;
    }

    size_t path_length = address_length - path_offset;
    size_t i = 0;
    while (i < path_length && un->sun_path[i] != '\0')
        i++;
    path_length = i;
    if (path_length == 0 || path_length >= sizeof(un->sun_path)) {
        errno = ENAMETOOLONG;
        return -1;
    }
    memcpy(path, un->sun_path, path_length);
    path[path_length] = '\0';
    return 0;
}

int
unix_socket_bind(int fd, const void *address, size_t address_length)
{
    unix_socket_t *sock = socket_from_fd(fd);
    if (!sock)
        return -1;
    if (sock->bound || sock->listening) {
        errno = EINVAL;
        return -1;
    }

    char path[sizeof(sock->path)];
    if (get_socket_address(address, address_length, path) < 0)
        return -1;

    for (size_t i = 0; i < UNIX_SOCKET_COUNT; i++) {
        if (sockets[i].used && sockets[i].bound &&
                strcmp(sockets[i].path, path) == 0) {
            errno = EADDRINUSE;
            return -1;
        }
    }

    strcpy(sock->path, path);
    sock->bound = 1;
    return 0;
}

int
unix_socket_listen(int fd, int backlog)
{
    unix_socket_t *sock = socket_from_fd(fd);
    if (!sock)
        return -1;
    if (!sock->bound || sock->peer >= 0) {
        errno = EINVAL;
        return -1;
    }

    if (backlog < 1)
        backlog = 1;
    if (backlog > UNIX_SOCKET_BACKLOG)
        backlog = UNIX_SOCKET_BACKLOG;
    sock->backlog = backlog;
    sock->listening = 1;
    return 0;
}

int
unix_socket_connect(int fd, const void *address, size_t address_length)
{
    unix_socket_t *client = socket_from_fd(fd);
    if (!client)
        return -1;
    if (client->peer >= 0 || client->listening) {
        errno = EISCONN;
        return -1;
    }

    char path[sizeof(client->path)];
    if (get_socket_address(address, address_length, path) < 0)
        return -1;

    unix_socket_t *listener = NULL;
    for (size_t i = 0; i < UNIX_SOCKET_COUNT; i++) {
        if (sockets[i].used && sockets[i].bound &&
                strcmp(sockets[i].path, path) == 0) {
            listener = &sockets[i];
            break;
        }
    }
    if (!listener || !listener->listening) {
        errno = ECONNREFUSED;
        return -1;
    }
    if (listener->accept_count >= listener->backlog) {
        errno = EAGAIN;
        return -1;
    }

    unix_socket_t *server = allocate_socket();
    if (!server)
        return -1;

    vfs_node_t *node = vfs_node_alloc("unix-connection", VFS_NODE_SOCKET);
    if (!node) {
        server->used = 0;
        return -1;
    }
    node->mode = S_IFSOCK | 0777;
    node->ops = &socket_node_ops;
    node->priv = server;
    server->node = node;
    server->peer = socket_index(client);
    client->peer = socket_index(server);

    int tail = (listener->accept_head + listener->accept_count) %
               UNIX_SOCKET_BACKLOG;
    listener->accept_queue[tail] = socket_index(server);
    listener->accept_count++;
    wake_waiter(&listener->accept_waiter);
    return 0;
}

int
unix_socket_accept(int fd, void *address, uint32_t *address_length, int flags)
{
    (void)flags;
    unix_socket_t *listener = socket_from_fd(fd);
    if (!listener)
        return -1;
    if (!listener->listening) {
        errno = EINVAL;
        return -1;
    }
    if (address && !address_length) {
        errno = EFAULT;
        return -1;
    }

    while (listener->accept_count == 0) {
        listener->accept_waiter = current_tcb;
        block_current();
        if (!listener->used) {
            errno = EBADF;
            return -1;
        }
    }

    int child_index = listener->accept_queue[listener->accept_head];
    unix_socket_t *child = &sockets[child_index];
    int accepted_fd = allocate_fd(child->node);
    if (accepted_fd < 0)
        return -1;

    listener->accept_head = (listener->accept_head + 1) % UNIX_SOCKET_BACKLOG;
    listener->accept_count--;

    if (address) {
        struct eucalypt_sockaddr_un peer_address = { .sun_family = AF_UNIX };
        uint32_t actual_length =
            (uint32_t)offsetof(struct eucalypt_sockaddr_un, sun_path) + 1;
        uint32_t amount = *address_length < actual_length
            ? *address_length : actual_length;
        memcpy(address, &peer_address, amount);
        *address_length = actual_length;
    }
    return accepted_fd;
}

int
unix_socket_unlink(const char *path)
{
    if (!path)
        return 0;
    for (size_t i = 0; i < UNIX_SOCKET_COUNT; i++) {
        unix_socket_t *sock = &sockets[i];
        if (sock->used && sock->bound && strcmp(sock->path, path) == 0) {
            sock->bound = 0;
            sock->path[0] = '\0';
            return 1;
        }
    }
    return 0;
}

void
unix_socket_close_node(vfs_node_t *node)
{
    if (!node || node->type != VFS_NODE_SOCKET)
        return;
    release_socket((unix_socket_t *)node->priv);
}

static int
socket_read_ready(vfs_file_t *file)
{
    vfs_node_t *node = file->node;
    if (node->type != VFS_NODE_SOCKET)
        return 1;

    unix_socket_t *sock = node->priv;
    if (!sock || !sock->used)
        return 1;
    if (sock->listening)
        return sock->accept_count > 0;
    return sock->read_count > 0 || sock->peer_closed;
}

static int
socket_write_ready(vfs_file_t *file)
{
    vfs_node_t *node = file->node;
    if (node->type != VFS_NODE_SOCKET)
        return 1;

    unix_socket_t *sock = node->priv;
    if (!sock || !sock->used || sock->listening || sock->peer < 0)
        return 0;
    unix_socket_t *peer = &sockets[sock->peer];
    return !peer->used || peer->peer_closed ||
           peer->read_count < UNIX_SOCKET_BUFFER_SIZE;
}

int
unix_socket_pselect(int nfds, uint64_t *read_set, uint64_t *write_set,
                    uint64_t *except_set, const struct timespec *timeout,
                    const void *sigmask)
{
    if (nfds < 0 || nfds > FD_SETSIZE_KERNEL)
        return -EINVAL;
    if (sigmask)
        return -ENOSYS;
    if (timeout && (timeout->tv_sec < 0 || timeout->tv_nsec < 0 ||
            timeout->tv_nsec >= 1000000000LL))
        return -EINVAL;
    uint64_t input_read[FD_WORD_COUNT] = {0};
    uint64_t input_write[FD_WORD_COUNT] = {0};
    uint64_t input_except[FD_WORD_COUNT] = {0};
    uint64_t ready_read[FD_WORD_COUNT] = {0};
    uint64_t ready_write[FD_WORD_COUNT] = {0};
    uint64_t ready_except[FD_WORD_COUNT] = {0};
    if (read_set)
        memcpy(input_read, read_set, sizeof(input_read));
    if (write_set)
        memcpy(input_write, write_set, sizeof(input_write));
    if (except_set)
        memcpy(input_except, except_set, sizeof(input_except));

    uint64_t remaining_ns = 0;
    int finite_timeout = timeout != NULL;
    if (finite_timeout) {
        uint64_t seconds = (uint64_t)timeout->tv_sec;
        uint64_t nanoseconds = (uint64_t)timeout->tv_nsec;
        if (seconds > (UINT64_MAX - nanoseconds) / 1000000000ULL)
            return -EINVAL;
        remaining_ns = seconds * 1000000000ULL + nanoseconds;
    }

    struct pcb *proc = sched_current_proc();
    if (!proc)
        return -EBADF;

    for (;;) {
        memset(ready_read, 0, sizeof(ready_read));
        memset(ready_write, 0, sizeof(ready_write));
        memset(ready_except, 0, sizeof(ready_except));
        int ready_count = 0;

        for (int fd = 0; fd < nfds; fd++) {
            uint64_t mask = 1ULL << (fd % FD_WORD_BITS);
            size_t word = (size_t)fd / FD_WORD_BITS;
            int wants_read = (input_read[word] & mask) != 0;
            int wants_write = (input_write[word] & mask) != 0;
            int wants_except = (input_except[word] & mask) != 0;
            if (!wants_read && !wants_write && !wants_except)
                continue;
            if (fd >= MAX_FDS || !proc->fd_table[fd])
                return -EBADF;

            int is_ready = 0;
            if (wants_read && socket_read_ready(proc->fd_table[fd])) {
                ready_read[word] |= mask;
                is_ready = 1;
            }
            if (wants_write && socket_write_ready(proc->fd_table[fd])) {
                ready_write[word] |= mask;
                is_ready = 1;
            }
            if (wants_except && proc->fd_table[fd]->node->type != VFS_NODE_SOCKET) {
                ready_except[word] |= mask;
                is_ready = 1;
            }
            ready_count += is_ready;
        }

        if (ready_count > 0 || (finite_timeout && remaining_ns == 0)) {
            if (read_set)
                memcpy(read_set, ready_read, sizeof(ready_read));
            if (write_set)
                memcpy(write_set, ready_write, sizeof(ready_write));
            if (except_set)
                memcpy(except_set, ready_except, sizeof(ready_except));
            return ready_count;
        }

        struct timespec nap = { .tv_sec = 0, .tv_nsec = SELECT_POLL_NS };
        uint64_t nap_ns = SELECT_POLL_NS;
        if (finite_timeout && remaining_ns < nap_ns) {
            nap.tv_nsec = (int64_t)remaining_ns;
            nap_ns = remaining_ns;
        }
        int sleep_result = sys_nanosleep(&nap, NULL);
        if (sleep_result < 0)
            return sleep_result;
        if (finite_timeout) {
            if (remaining_ns <= nap_ns)
                remaining_ns = 0;
            else
                remaining_ns -= nap_ns;
        }
    }
}
