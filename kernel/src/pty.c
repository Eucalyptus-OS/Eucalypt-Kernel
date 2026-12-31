#include <stdint.h>
#include <stddef.h>
#include <limine.h>
#include <portio.h>
#include <mm/memory.h>
#include <mm/heap.h>
#include <fs/vfs.h>
#include <fs/devfs.h>
#include <tty.h>
#include <logging/print.h>
#include <multitasking/sched.h>
#include <multitasking/proc.h>
#include <multitasking/thread.h>
#include <abi/errno.h>

static tty_t pty;          // slave side: /dev/ttyp0
static tty_ring_t out;     // stuff waiting for tmterm

static void out_push(tty_t *t, char c) {
    (void)t;
    if (out.count == TTY_BUF_SIZE) return;
    out.data[out.tail] = (uint8_t)c;
    out.tail = (out.tail + 1) % TTY_BUF_SIZE;
    out.count++;
}

static ssize_t master_read(devfs_dev_t *d, void *buf, size_t n) {
    (void)d;
    if (!out.count) return -EAGAIN;   // never block tmterm
    size_t i = 0;
    for (; i < n && out.count; i++, out.count--) {
        ((uint8_t *)buf)[i] = out.data[out.head];
        out.head = (out.head + 1) % TTY_BUF_SIZE;
    }
    return i;
}

static ssize_t master_write(devfs_dev_t *d, const void *buf, size_t n) {
    (void)d;
    for (size_t i = 0; i < n; i++) {
        char c = ((const char *)buf)[i];
        if (c == '\b' && (pty.termios.c_lflag & ICANON))
            c = 0x7F;
        tty_input(&pty, c);
    }
    return n;
}

static ssize_t slave_read(devfs_dev_t *d, void *buf, size_t n) {
    (void)d;
    return tty_read(&pty, buf, n);
}

static ssize_t slave_write(devfs_dev_t *d, const void *buf, size_t n) {
    (void)d;
    size_t i = 0;
    for (; i < n && out.count + 2 <= TTY_BUF_SIZE; i++) {
        char c = ((const char *)buf)[i];
        if (c == '\n' && (pty.termios.c_oflag & ONLCR)) out_push(&pty, '\r');
        out_push(&pty, c);
    }
    return i;
}

tty_t *pty_slave(void) { return &pty; }

void pty_init(void) {
    pty.putchar = out_push;   // echo goes to tmterm, not the screen
    pty.termios = tty_get(0)->termios;
    pty.termios.c_iflag = ICRNL;
    pty.termios.c_oflag = OPOST | ONLCR;
    pty.termios.c_lflag = ECHO | ECHOE | ICANON | ISIG;
    devfs_register("ptyp0", master_read, master_write, NULL);
    devfs_register("ttyp0", slave_read, slave_write, NULL);
}