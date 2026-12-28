#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <sync/spinlock.h>
#include <tendril/tendril.h>

struct usb_hc_ctx {
    uint8_t bus;
    uint8_t dev;
    uint8_t func;
    bool is_io;        // UHCI uses IO space BAR
    uint16_t io_base;  // IO base (UHCI)
    uintptr_t mmio_base; // MMIO base (OHCI/EHCI/XHCI)
    spinlock_t lock;
    struct tendril_hc *hc;
    bool ready;
};
