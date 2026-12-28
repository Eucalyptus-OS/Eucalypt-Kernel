#pragma once

// Probe PCI for USB controllers and start Tendril.
void usb_init(void);
// Poll all registered USB controllers (safe to call periodically).
void usb_poll(void);
