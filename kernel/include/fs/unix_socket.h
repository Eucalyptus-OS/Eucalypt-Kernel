#pragma once

#include <stdint.h>
#include <stddef.h>
#include <fs/vfs.h>

int unix_socket_create(int family, int type, int protocol);
int unix_socket_bind(int fd, const void *address, size_t address_length);
int unix_socket_listen(int fd, int backlog);
int unix_socket_accept(int fd, void *address, uint32_t *address_length, int flags);
int unix_socket_connect(int fd, const void *address, size_t address_length);
int unix_socket_unlink(const char *path);
int unix_socket_pselect(int nfds, uint64_t *read_set, uint64_t *write_set,
                        uint64_t *except_set, const struct timespec *timeout,
                        const void *sigmask);
void unix_socket_close_node(vfs_node_t *node);
