#include <stdint.h>
#include <stddef.h>
#include <mm/memory.h>
#include <input/keyboard.h>
#include <fs/devfs.h>
#include <fs/vfs.h>
#include <multitasking/sched.h>
#include <multitasking/thread.h>
#include <abi/errno.h>
#include <logging/print.h>
#include <input/evdev.h>

// Number of input_event records each device ring can hold.
#define EVDEV_RING_SIZE 64
#define MICE_PACKET_SIZE 4

// The evdev devices this kernel exposes: event0 (keyboard) and event1 (mouse).
#define EVDEV_NUM_DEVICES 2

// evdev ioctl request codes, encoded with the Linux _IOR() layout (type 'E').
#define EVIOCGVERSION 0x80044501u
#define EVIOCGID      0x80084502u
// EVIOCGNAME(len) is _IOR('E', 0x06, len): the low 16 bits always hold
// type|nr regardless of len, while (req >> 16) & 0x3FFF carries the size.
#define EVIOCGNAME_TAG  0x4506u
#define EVIOCGNAME_MASK 0xFFFFu

// Linux input_id fields returned by EVIOCGID.
struct input_id {
    uint16_t bustype;
    uint16_t vendor;
    uint16_t product;
    uint16_t version;
};

#define BUS_I8042      0x08
#define EVDEV_VERSION  0x010001

// Ring + read state shared between the ISR (producer) and read() for one device.
struct evdev_dev {
    const char *name;        // device name returned by EVIOCGNAME
    uint16_t    product;     // EVIOCGID product id
    struct input_event ring[EVDEV_RING_SIZE];
    uint32_t head;           // oldest event
    uint32_t tail;           // next write slot
    uint32_t count;
    struct tcb *waiter;      // thread blocked in this device's read
};

struct mice_compat_dev {
    uint8_t packets[EVDEV_RING_SIZE][MICE_PACKET_SIZE];
    uint32_t head;
    uint32_t tail;
    uint32_t count;
    struct tcb *waiter;
    int32_t dx;
    int32_t dy;
    int32_t wheel;
    uint8_t buttons;
};

static struct evdev_dev g_devices[EVDEV_NUM_DEVICES] = {
    { .name = "Eucalypt PS/2 Keyboard", .product = 0x0001 },
    { .name = "Eucalypt PS/2 Mouse",    .product = 0x0002 },
};
static struct mice_compat_dev g_mice;

// Keyboard auto-repeat detection state (only meaningful for EVDEV_KBD).
static uint8_t g_prev_ext;
static uint8_t g_prev_code;
static uint8_t g_prev_down;

static uint64_t evdev_rdtsc() {
    uint32_t lo, hi;
    asm volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

// Translate a keyboard.c key (set-1 scancode, bit 7 = E0-extended) to a Linux
// KEY_* code. Set-1 scancodes already equal their KEY_* values for nearly every
// key, so only the numpad asterisk and the E0-extended block need a table.
static uint16_t evdev_scancode_to_key(uint8_t key) {
    if (key & KB_KEY_EXTENDED) {
        switch (key & 0x7F) {
            case 0x1C: return 96;  // KEY_KPENTER
            case 0x1D: return 97;  // KEY_RIGHTCTRL
            case 0x35: return 98;  // KEY_KPSLASH
            case 0x38: return 100; // KEY_RIGHTALT
            case 0x47: return 102; // KEY_HOME
            case 0x48: return 103; // KEY_UP
            case 0x49: return 104; // KEY_PAGEUP
            case 0x4B: return 105; // KEY_LEFT
            case 0x4D: return 106; // KEY_RIGHT
            case 0x4F: return 107; // KEY_END
            case 0x50: return 108; // KEY_DOWN
            case 0x51: return 109; // KEY_PAGEDOWN
            case 0x52: return 110; // KEY_INSERT
            case 0x53: return 111; // KEY_DELETE
            case 0x5B: return 125; // KEY_LEFTMETA
            case 0x5C: return 126; // KEY_RIGHTMETA
            case 0x5D: return 127; // KEY_COMPOSE (menu key)
            default:   return 0;
        }
    }
    if (key == 0x37)
        return 63;                 // KEY_KPASTERISK (numpad *)
    if (key < 128)
        return key;                // every other set-1 code is its own KEY_*
    return 0;
}

static int8_t clamp_mouse_delta(int32_t *value) {
    int32_t out = *value;
    if (out > 127)
        out = 127;
    else if (out < -127)
        out = -127;
    *value -= out;
    return (int8_t)out;
}

static void mice_compat_emit(uint16_t type, uint16_t code, int32_t value) {
    if (type == EV_REL) {
        if (code == REL_X)
            g_mice.dx += value;
        else if (code == REL_Y)
            g_mice.dy -= value;
        else if (code == REL_WHEEL)
            g_mice.wheel += value;
        return;
    }

    if (type == EV_KEY) {
        if (code == BTN_LEFT)
            g_mice.buttons = (uint8_t)((g_mice.buttons & ~1u) | (value ? 1u : 0u));
        else if (code == BTN_RIGHT)
            g_mice.buttons = (uint8_t)((g_mice.buttons & ~2u) | (value ? 2u : 0u));
        else if (code == BTN_MIDDLE)
            g_mice.buttons = (uint8_t)((g_mice.buttons & ~4u) | (value ? 4u : 0u));
        return;
    }

    if (type != EV_SYN || code != SYN_REPORT)
        return;

    uint8_t packet[MICE_PACKET_SIZE];
    int8_t dx = clamp_mouse_delta(&g_mice.dx);
    int8_t dy = clamp_mouse_delta(&g_mice.dy);
    int8_t wheel = clamp_mouse_delta(&g_mice.wheel);
    packet[0] = (uint8_t)(0x08 | (g_mice.buttons & 0x07));
    if (dx < 0)
        packet[0] |= 0x10;
    if (dy < 0)
        packet[0] |= 0x20;
    packet[1] = (uint8_t)dx;
    packet[2] = (uint8_t)dy;
    packet[3] = (uint8_t)wheel;

    if (g_mice.count < EVDEV_RING_SIZE) {
        memcpy(g_mice.packets[g_mice.tail], packet, sizeof(packet));
        g_mice.tail = (g_mice.tail + 1) % EVDEV_RING_SIZE;
        g_mice.count++;
    }
    if (g_mice.waiter) {
        unblock(g_mice.waiter);
        g_mice.waiter = NULL;
    }
}

// Stamp one event with the current time and publish it to the device ring,
// waking any blocked reader. Runs in an IRQ handler.
void evdev_emit(uint32_t dev, uint16_t type, uint16_t code, int32_t value) {
    if (dev >= EVDEV_NUM_DEVICES)
        return;
    struct evdev_dev *d = &g_devices[dev];

    struct input_event ev;
    uint64_t tsc = evdev_rdtsc();
    ev.tv_sec  = (int64_t)(tsc / 1000000000ULL);
    ev.tv_usec = (int64_t)((tsc % 1000000000ULL) / 1000ULL);
    ev.type  = type;
    ev.code  = code;
    ev.value = value;

    if (d->count < EVDEV_RING_SIZE) {
        d->ring[d->tail] = ev;
        d->tail = (d->tail + 1) % EVDEV_RING_SIZE;
        d->count++;
    }

    if (d->waiter) {
        unblock(d->waiter);
        d->waiter = NULL;
    }

    if (dev == EVDEV_MSE)
        mice_compat_emit(type, code, value);
}

// Keyboard ISR hook: emit an EV_MSC + EV_KEY + EV_SYN packet per event.
void evdev_report(uint8_t key, uint8_t value) {
    uint16_t code = evdev_scancode_to_key(key);
    if (code == 0)
        return;

    // PS/2 auto-repeat resends the make code with no break in between; detect
    // that and report it as a repeat (value 2) like Linux does.
    uint8_t ext  = (key & KB_KEY_EXTENDED) ? 1 : 0;
    uint8_t base = key & 0x7F;
    if (value == 1 && g_prev_down &&
        g_prev_ext == ext && g_prev_code == base)
        value = 2;

    if (value == 1) {
        g_prev_down = 1;
        g_prev_ext  = ext;
        g_prev_code = base;
    } else if (value == 0) {
        g_prev_down = 0;
    }

    evdev_emit(EVDEV_KBD, EV_MSC, MSC_SCAN, key);
    evdev_emit(EVDEV_KBD, EV_KEY, code, value);
    evdev_emit(EVDEV_KBD, EV_SYN, SYN_REPORT, 0);
}

// Move up to count worth of queued events into the caller's buffer. Whole
// 24-byte events only; a short tail stays queued for the next call.
static ssize_t evdev_drain(struct evdev_dev *d, void *buf, size_t count) {
    uint8_t *out = (uint8_t *)buf;
    size_t n = 0;
    while (n + sizeof(struct input_event) <= count) {
        if (d->count == 0)
            break;
        memcpy(out + n, &d->ring[d->head], sizeof(struct input_event));
        d->head = (d->head + 1) % EVDEV_RING_SIZE;
        d->count--;
        n += sizeof(struct input_event);
    }
    return (ssize_t)n;
}

// Pop queued events into the caller's buffer, blocking until at least one is
// available. Like the rest of the kernel's syscall backends, a negative return
// has to be accompanied by a matching errno: the syscall layer translates a
// failure into -errno by reading the global, not by inspecting our return value.
static ssize_t evdev_read(devfs_dev_t *dev, void *buf, size_t count) {
    struct evdev_dev *d = (struct evdev_dev *)dev->priv;
    if (!buf || count == 0) {
        errno = EINVAL;
        return -1;
    }

    while (d->count == 0) {
        struct pcb *p = current_tcb ? current_tcb->parent : NULL;
        if (p && (p->sigstate.pending & ~p->sigstate.blocked)) {
            errno = EINTR;
            return -1;
        }
        if (!current_tcb)
            return 0;
        asm volatile ("cli");
        if (d->count > 0) {
            asm volatile ("sti");
            break;
        }
        d->waiter = current_tcb;
        block_current();
    }

    return evdev_drain(d, buf, count);
}

// O_NONBLOCK read: return whatever is queued, or -EAGAIN if the ring is empty.
// Never sleeps, so a client can poll both devices in one event-loop pass.
static ssize_t evdev_read_nb(devfs_dev_t *dev, void *buf, size_t count) {
    struct evdev_dev *d = (struct evdev_dev *)dev->priv;
    if (!buf || count < sizeof(struct input_event)) {
        errno = EINVAL;
        return -1;
    }
    if (d->count == 0) {
        errno = EAGAIN;
        return -1;
    }
    return evdev_drain(d, buf, count);
}

static int evdev_ioctl(devfs_dev_t *dev, unsigned long req, void *arg) {
    struct evdev_dev *d = (struct evdev_dev *)dev->priv;
    if (!arg)
        return -1;

    switch (req) {
        case EVIOCGVERSION:
            *(int *)arg = EVDEV_VERSION;
            return 0;
        case EVIOCGID: {
            struct input_id id;
            id.bustype = BUS_I8042;
            id.vendor  = 0x0001;
            id.product = d->product;
            id.version = 0x0100;
            memcpy(arg, &id, sizeof(id));
            return 0;
        }
        default:
            break;
    }

    if (((unsigned long)req & EVIOCGNAME_MASK) == EVIOCGNAME_TAG) {
        size_t avail = (size_t)((req >> 16) & 0x3FFF);
        if (avail == 0)
            return 0;
        size_t len = 0;
        while (d->name[len] != 0)
            len++;
        size_t n = len + 1;          // include the terminating NUL
        if (n > avail)
            n = avail;
        memcpy(arg, d->name, n);
        ((char *)arg)[n - 1] = 0;
        return (int)n;
    }
    return -1;
}

static ssize_t mice_read_packet(devfs_dev_t *dev, void *buf, size_t count) {
    (void)dev;

    if (!buf || count < MICE_PACKET_SIZE) {
        errno = EINVAL;
        return -1;
    }

    for (;;) {
        asm volatile ("cli");
        if (g_mice.count > 0) {
            memcpy(buf, g_mice.packets[g_mice.head], MICE_PACKET_SIZE);
            g_mice.head = (g_mice.head + 1) % EVDEV_RING_SIZE;
            g_mice.count--;
            asm volatile ("sti");
            return MICE_PACKET_SIZE;
        }

        struct pcb *p = current_tcb ? current_tcb->parent : NULL;
        if (p && (p->sigstate.pending & ~p->sigstate.blocked)) {
            asm volatile ("sti");
            errno = EINTR;
            return -1;
        }
        if (!current_tcb) {
            asm volatile ("sti");
            return 0;
        }
        g_mice.waiter = current_tcb;
        block_current();
    }
}

static ssize_t mice_read_packet_nb(devfs_dev_t *dev, void *buf, size_t count) {
    (void)dev;
    if (!buf || count < MICE_PACKET_SIZE) {
        errno = EINVAL;
        return -1;
    }

    asm volatile ("cli");
    if (g_mice.count == 0) {
        asm volatile ("sti");
        errno = EAGAIN;
        return -1;
    }

    memcpy(buf, g_mice.packets[g_mice.head], MICE_PACKET_SIZE);
    g_mice.head = (g_mice.head + 1) % EVDEV_RING_SIZE;
    g_mice.count--;
    asm volatile ("sti");
    return MICE_PACKET_SIZE;
}

void evdev_init() {
    static const char *devnames[EVDEV_NUM_DEVICES] = { "event0", "event1" };
    for (int i = 0; i < EVDEV_NUM_DEVICES; i++) {
        if (devfs_register(devnames[i], evdev_read, NULL, &g_devices[i]) != 0)
            continue;
        devfs_dev_t *dev = devfs_get(devnames[i]);
        if (dev) {
            dev->ioctl = evdev_ioctl;
            dev->read_nb = evdev_read_nb;
        }
    }
    if (devfs_register("input/mice", mice_read_packet, NULL, NULL) != 0) {
        print("evdev: failed to register /dev/input/mice\n");
        return;
    }
    devfs_dev_t *mice = devfs_get("input/mice");
    if (!mice) {
        print("evdev: registered /dev/input/mice without a device record\n");
        return;
    }
    mice->read_nb = mice_read_packet_nb;
}