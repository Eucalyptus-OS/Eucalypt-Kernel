#include <stdint.h>
#include <stdbool.h>
#include <logging/print.h>
#include <pci.h>
#include <mm/hhdm.h>
#include <mm/page.h>
#include <mm/memory.h>
#include <tendril/tendril.h>
#include <tendril/net.h>
#include <multitasking/proc.h>
#include <multitasking/sched.h>
#include <apic.h>
#include <usb/usb.h>
#include "usb_internal.h"

#define MAX_USB_HC 8

static struct usb_hc_ctx g_hc[MAX_USB_HC];
static int g_hc_count = 0;
static bool g_usb_poll_started = false;

// Networking next steps (USB CDC ECM/NCM/RNDIS via Tendril):
// - Keep a netif/device table (struct tendril_net*, name, MAC, mtu, link state).
// - On attach: read tendril_net_mac/max_frame/mtu, set packet filter
//   (directed|broadcast|all-multicast), create/register a kernel netif.
// - On link up/down: update netif carrier state.
// - On receive: hand Ethernet frame into the network stack rx queue (L2/L3).
// - Implement TX path: netif -> tendril_net_send(); handle async completion.
// - Add DHCP/ARP/IP/UDP/TCP (or a minimal stack) and socket/syscall plumbing.
// - Wire usb_poll() to a real timer/IRQ cadence (not just a coarse sleep).
// - Support hot-unplug cleanup and multiple NICs (USB + PCI).

static void net_attach(struct tendril_net *net) {
    (void)net;
    // TODO(networking): register netif, cache MAC/MTU, configure filter.
    print("usb-net: attach\n");
}

static void net_detach(struct tendril_net *net) {
    (void)net;
    // TODO(networking): unregister netif and drop queued tx/rx buffers.
    print("usb-net: detach\n");
}

static void net_link(struct tendril_net *net, bool up, uint32_t rx_bps, uint32_t tx_bps) {
    (void)net;
    // TODO(networking): propagate carrier/speed to netif.
    print("usb-net: link %s rx=%u tx=%u\n", up ? "up" : "down", rx_bps, tx_bps);
}

static void net_receive(struct tendril_net *net, const uint8_t *frame, size_t len) {
    (void)net;
    (void)frame;
    // TODO(networking): push frame into network rx path (copy before return).
    print("usb-net: rx frame len=%u\n", (unsigned)len);
}

static const struct tendril_net_callbacks g_net_cb = {
    .attach = net_attach,
    .detach = net_detach,
    .link = net_link,
    .receive = net_receive,
};

static void usb_try_add(uint8_t bus, uint8_t dev, uint8_t func) {
    uint8_t class_code = pci_config_read_byte(bus, dev, func, PCI_OFFSET_CLASS_CODE);
    uint8_t subclass   = pci_config_read_byte(bus, dev, func, PCI_OFFSET_SUBCLASS);
    uint8_t progif     = pci_config_read_byte(bus, dev, func, PCI_OFFSET_PROG_IF);

    if (class_code != PCI_CLASS_SERIAL || subclass != PCI_SUBCLASS_USB)
        return;

    uint32_t cc = ((uint32_t)class_code << 16) | ((uint32_t)subclass << 8) | progif;
    int type = 0;
    if (!tendril_pci_hc_type(cc, &type)) {
        print("usb: unknown usb prog-if %x at %x:%x.%x\n", progif, bus, dev, func);
        return;
    }

    if (g_hc_count >= MAX_USB_HC) {
        print("usb: too many controllers\n");
        return;
    }

    struct usb_hc_ctx *ctx = &g_hc[g_hc_count];
    memset(ctx, 0, sizeof(*ctx));
    ctx->bus = bus;
    ctx->dev = dev;
    ctx->func = func;
    ctx->lock = 0;

    // Enable memory/IO + bus mastering.
    pci_enable_device(bus, dev, func);

    // BAR0: IO for UHCI, MMIO for others.
    uint32_t bar0 = pci_config_read_dword(bus, dev, func, 0x10);
    if (type == TENDRIL_HC_UHCI) {
        ctx->is_io = true;
        ctx->io_base = (uint16_t)(bar0 & ~0x1Fu);
    } else {
        ctx->is_io = false;
        uint64_t base;
        if ((bar0 & 0x6) == 0x4) {
            uint32_t bar1 = pci_config_read_dword(bus, dev, func, 0x14);
            base = ((uint64_t)bar1 << 32) | (bar0 & ~0xFULL);
        } else {
            base = bar0 & ~0xFULL;
        }
        // Map a generous window (64KB) for MMIO regs.
        for (uint64_t off = 0; off < 0x10000; off += PAGE_SIZE) {
            paging_map_page(kernel_pml4, phys_to_virt(base + off), base + off,
                            PAGE_PRESENT | PAGE_WRITABLE | PAGE_DISABLE_CACHE);
        }
        ctx->mmio_base = (uintptr_t)phys_to_virt(base);
    }

    struct tendril_hc_config cfg = {0};
    cfg.type = type;
    cfg.ctx = ctx;
    cfg.pci = true;
    cfg.irq = false; // poll mode for now
    cfg.quirks = 0;
    cfg.regs_size = 0;

    struct tendril_hc *hc = NULL;
    int st = tendril_hc_add(&cfg, &hc);
    if (st != TENDRIL_OK) {
        print("usb: tendril_hc_add failed for %x:%x.%x type=%d err=%d\n", bus, dev, func, type, st);
        return;
    }

    ctx->hc = hc;
    ctx->ready = true;
    g_hc_count++;
    print("usb: controller added %x:%x.%x type=%d\n", bus, dev, func, type);
}

void usb_poll(void) {
    for (int i = 0; i < g_hc_count; i++) {
        if (g_hc[i].ready && g_hc[i].hc)
            (void)tendril_hc_poll(g_hc[i].hc);
    }
}

// Kernel thread: poll USB controllers periodically so enumeration/protocols progress.
static void usb_poll_thread(void) {
    for (;;) {
        usb_poll();
        // Sleep ~10ms worth of ticks; coarse but enough for poll-mode bringup.
        block_current_timeout(system_ticks + 1);
        schedule();
    }
}

void usb_init(void) {
    g_hc_count = 0;

    // Register class drivers before adding controllers.
    tendril_net_register(&g_net_cb);

    print("usb: scanning PCI for USB controllers...\n");
    for (uint16_t bus = 0; bus < 256; bus++) {
        for (uint8_t dev = 0; dev < 32; dev++) {
            uint16_t vendor = pci_check_vendor((uint8_t)bus, dev, 0);
            if (vendor == PCI_VENDOR_NONE) continue;
            uint8_t header = pci_get_header_type((uint8_t)bus, dev, 0);
            uint8_t funcs = (header & 0x80) ? 8 : 1;
            for (uint8_t func = 0; func < funcs; func++) {
                if (pci_check_vendor((uint8_t)bus, dev, func) == PCI_VENDOR_NONE) continue;
                usb_try_add((uint8_t)bus, dev, func);
            }
        }
    }
    print("usb: %d controller(s) registered\n", g_hc_count);

    if (!g_usb_poll_started) {
        struct pcb *p = proc_create(usb_poll_thread);
        if (p) {
            g_usb_poll_started = true;
            print("usb: poll thread started\n");
        } else {
            print("usb: failed to start poll thread\n");
        }
    }
}
