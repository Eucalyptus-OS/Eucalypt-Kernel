/* SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (C) 2026 Mintsuki and contributors.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* Parts of this file are derived from FreeBSD's
 * sys/dev/usb/controller/xhci_pci.c and sys/dev/usb/controller/xhci.c (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2010-2022 Hans Petter Selasky
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* Parts of this file are derived from FreeBSD's sys/dev/usb/controller/ehci.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2008 Hans Petter Selasky. All rights reserved.
 * Copyright (c) 2004 The NetBSD Foundation, Inc. All rights reserved.
 * Copyright (c) 2004 Lennart Augustsson. All rights reserved.
 * Copyright (c) 2004 Charles M. Hannum. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* Parts of this file are derived from FreeBSD's
 * sys/dev/usb/controller/ehci_pci.c (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 1998 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation by
 * Lennart Augustsson (augustss@carlstedt.se) at Carlstedt Research &
 * Technology.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE NETBSD FOUNDATION, INC. AND CONTRIBUTORS
 * ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* Parts of this file are derived from FreeBSD's sys/dev/usb/quirk/usb_quirk.h
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2008 Hans Petter Selasky. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef TENDRIL_TENDRIL_H
#define TENDRIL_TENDRIL_H 1

#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
#   error "Tendril needs C99 or later."
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/spec.h>

#ifdef __cplusplus
extern "C" {
#endif

// Status codes, which functions return and callbacks receive as int.
#define TENDRIL_OK 0
#define TENDRIL_ERR_NO_MEMORY 1
#define TENDRIL_ERR_INVALID 2
#define TENDRIL_ERR_UNSUPPORTED 3
#define TENDRIL_ERR_BUSY 4
#define TENDRIL_ERR_TIMEOUT 5
#define TENDRIL_ERR_CANCELLED 6
#define TENDRIL_ERR_NO_DEVICE 7
#define TENDRIL_ERR_STALL 8
#define TENDRIL_ERR_IO 9
#define TENDRIL_ERR_BABBLE 10
#define TENDRIL_ERR_OVERRUN 11
#define TENDRIL_ERR_SHORT 12
#define TENDRIL_ERR_BANDWIDTH 13
#define TENDRIL_ERR_MISSED 14
#define TENDRIL_ERR_CONTROLLER 15
#define TENDRIL_ERR_PROTOCOL 16
#define TENDRIL_ERR_NO_MEDIUM 17
#define TENDRIL_ERR_MEDIUM_CHANGED 18
#define TENDRIL_ERR_WRITE_PROTECTED 19
#define TENDRIL_ERR_SUSPENDED 20
#define TENDRIL_ERR_NO_POWER 21
#define TENDRIL_ERR_HALTED 22
#define TENDRIL_ERR_RESET 23

#define TENDRIL_SPEED_LOW 0
#define TENDRIL_SPEED_FULL 1
#define TENDRIL_SPEED_HIGH 2
#define TENDRIL_SPEED_SUPER 3
#define TENDRIL_SPEED_SUPER_PLUS 4
#define TENDRIL_SPEED_SUPER_PLUS_X2 5

#define TENDRIL_HC_UHCI 0
#define TENDRIL_HC_OHCI 1
#define TENDRIL_HC_EHCI 2
#define TENDRIL_HC_XHCI 3

const char *tendril_status_str(int status);
const char *tendril_speed_str(int speed);
const char *tendril_hc_type_str(int type);

// Messages above `level` are dropped before formatting.
void tendril_set_log_level(int level);

struct tendril_hc;
struct tendril_device;
struct tendril_interface;
struct tendril_endpoint;

// Private bookkeeping embedded in public structures.
struct tendril_list {
    struct tendril_list *prev;
    struct tendril_list *next;
};

struct tendril_work {
    struct tendril_list node;
    void (*fn)(struct tendril_work *work);
};

struct tendril_timer {
    struct tendril_list node;
    uint64_t deadline;
    struct tendril_work work;
};

struct tendril_dma_segment {
    uint64_t addr;
    size_t len;
};

// Host controllers

// Controller workarounds, normally applied from the built-in tables. Those
// with a counterpart in FreeBSD's sys/dev/usb/controller/xhci.c, xhci_pci.c,
// ehci.c, and ehci_pci.c (BSD-2-Clause) mean the same as there.
// BEGIN FreeBSD sys/dev/usb/controller/xhci_pci.c
#define TENDRIL_HC_QUIRK_NO_64BIT ((uint32_t)1 << 0)
// END FreeBSD sys/dev/usb/controller/xhci_pci.c
#define TENDRIL_HC_QUIRK_NO_HANDOFF ((uint32_t)1 << 1)
// BEGIN FreeBSD sys/dev/usb/controller/xhci_pci.c
// Advisory for the embedder: MSI is broken on this controller.
#define TENDRIL_HC_QUIRK_NO_MSI ((uint32_t)1 << 2)
#define TENDRIL_HC_QUIRK_INTEL_PORT_ROUTING ((uint32_t)1 << 3)
// END FreeBSD sys/dev/usb/controller/xhci_pci.c
// BEGIN FreeBSD sys/dev/usb/controller/xhci.c
#define TENDRIL_HC_QUIRK_NO_PORT_DISABLE ((uint32_t)1 << 4)
// END FreeBSD sys/dev/usb/controller/xhci.c
#define TENDRIL_HC_QUIRK_NO_STREAMS ((uint32_t)1 << 5)
// BEGIN FreeBSD sys/dev/usb/controller/xhci.c, xhci_pci.c
#define TENDRIL_HC_QUIRK_XHCI_CTRL_STEP ((uint32_t)1 << 6)
// Interrupt moderation for 4000 interrupts per second instead of 8000.
#define TENDRIL_HC_QUIRK_XHCI_IMOD_LP ((uint32_t)1 << 7)
// END FreeBSD sys/dev/usb/controller/xhci.c, xhci_pci.c
// BEGIN FreeBSD sys/dev/usb/controller/ehci.c, ehci_pci.c
// Interrupts can get lost: poll again shortly after each one.
#define TENDRIL_HC_QUIRK_EHCI_LOST_INTR ((uint32_t)1 << 8)
// END FreeBSD sys/dev/usb/controller/ehci.c, ehci_pci.c

struct tendril_hc_config {
    int type;
    // Handed back to every glue function called for this controller.
    void *ctx;
    // The PCI configuration space glue functions work for this controller.
    bool pci;
    // The embedder routes the controller's interrupt to tendril_hc_irq().
    bool irq;
    // TENDRIL_HC_QUIRK_* to apply on top of the built-in tables.
    uint32_t quirks;
    // The size in bytes of the register window, or 0 if unknown. Where it is
    // known, registers that the controller's registers point at are read only
    // within it.
    size_t regs_size;
};

// Maps a PCI class code (class << 16 | subclass << 8 | prog-if) to a type.
bool tendril_pci_hc_type(uint32_t class_code, int *type);

// The built-in quirks of a PCI controller, for checks before tendril_hc_add().
uint32_t tendril_pci_hc_quirks(int type, uint16_t vendor, uint16_t device);

// Takes the controller over from firmware, resets and starts it. Enumeration
// then proceeds as tendril_hc_poll() is called. An EHCI controller is added
// before its companions, or at least before they are polled, as they would
// enumerate its high-speed devices at full speed until it is.
int tendril_hc_add(const struct tendril_hc_config *config, struct tendril_hc **out);

// Halts the controller, and resets it unless it is a UHCI controller, then
// detaches every device, whose transfers fail with TENDRIL_ERR_NO_DEVICE, and
// frees the controller. It must not be called from a callback.
void tendril_hc_remove(struct tendril_hc *hc);

// Interrupt handler entry point. Safe in any context, as it only acknowledges
// the interrupt and holds off further ones; tendril_hc_poll() must be called
// afterwards. Returns whether the controller was interrupting.
bool tendril_hc_irq(struct tendril_hc *hc);

// Processes completions, port changes and timers, and invokes callbacks.
// Returns the time, per tendril_glue_time_ns(), by which it must be called
// again, or UINT64_MAX. Calls for one controller must not overlap, except when
// nested from within callbacks. The outermost call resets and starts again a
// controller that failed, its devices enumerated anew, up to three times in a
// row, a failure ten minutes or more after its last start ending the row; it
// then stays dead, as a controller taken away, whose registers read as all
// ones, does once it is seen to be.
uint64_t tendril_hc_poll(struct tendril_hc *hc);

// Calls tendril_hc_poll() until *flag becomes true.
void tendril_hc_wait(struct tendril_hc *hc, volatile bool *flag);

// Whether every port has been looked at since tendril_hc_add() and none is
// busy: none is mid-way through a change, no device is being enumerated or
// handed to a companion controller, and no SuperSpeed link is still training.
// True once the controller has died. Drivers may still be setting their
// devices up: see tendril_hc_ready().
bool tendril_hc_settled(struct tendril_hc *hc);

// Whether the devices plugged in so far are all up: tendril_hc_settled()
// holds, no device is changing configuration or awaits drivers registered
// after it was added, every interface a driver claimed has been set up or
// given up on, every port the library switched on with nothing connected has
// had TSVLD_CON_PWD (USB 2.0 Connect Timing ECN) for a device to connect and
// its hub the time to report it, and every root port a controller's reset left
// disconnected the time to see a device still on it. True once the controller
// has died.
bool tendril_hc_ready(struct tendril_hc *hc);

// Prepares the controller for system sleep: suspends every device, arming
// remote wakeup on those that support it if `wake`, then stops the controller.
// On failure, the devices suspended so far are resumed. Calls
// tendril_hc_poll() until done, so it must not be called from a callback.
int tendril_hc_suspend(struct tendril_hc *hc, bool wake);

// Restarts the controller after system sleep and resumes its devices. A
// controller that lost its state is reset instead, and its devices enumerated
// again. Calls tendril_hc_poll() until done, so it must not be called from a
// callback.
int tendril_hc_resume(struct tendril_hc *hc);

int tendril_hc_type(struct tendril_hc *hc);
uint32_t tendril_hc_quirks(struct tendril_hc *hc);
size_t tendril_hc_num_ports(struct tendril_hc *hc);
struct tendril_device *tendril_hc_port_device(struct tendril_hc *hc, uint8_t port);

// The current frame, counting 1 ms frames in 32 bits; isochronous start frames
// count the same way. The count follows the controller's own counter, which
// wraps every 2048 frames (65536 on OHCI), so it falls behind by whole wraps
// if tendril_hc_poll() goes uncalled for that long.
uint32_t tendril_hc_frame_number(struct tendril_hc *hc);

// Devices

// BEGIN FreeBSD sys/dev/usb/quirk/usb_quirk.h
// Device workarounds, normally applied from the built-in table: FreeBSD's
// UQ_NO_STRINGS, UQ_SWAP_UNICODE, UQ_CFG_INDEX_*, UQ_BUS_POWERED, and
// UQ_MSC_DYMO_EJECT from its sys/dev/usb/quirk/usb_quirk.h (BSD-2-Clause).
#define TENDRIL_DEV_QUIRK_NO_STRINGS ((uint32_t)1 << 0)
#define TENDRIL_DEV_QUIRK_SWAP_UNICODE ((uint32_t)1 << 1)
#define TENDRIL_DEV_QUIRK_CONFIG_INDEX_0 ((uint32_t)1 << 2)
#define TENDRIL_DEV_QUIRK_CONFIG_INDEX_1 ((uint32_t)1 << 3)
#define TENDRIL_DEV_QUIRK_CONFIG_INDEX_2 ((uint32_t)1 << 4)
#define TENDRIL_DEV_QUIRK_CONFIG_INDEX_3 ((uint32_t)1 << 5)
#define TENDRIL_DEV_QUIRK_CONFIG_INDEX_4 ((uint32_t)1 << 6)
#define TENDRIL_DEV_QUIRK_BUS_POWERED ((uint32_t)1 << 7)
#define TENDRIL_DEV_QUIRK_DYMO_EJECT ((uint32_t)1 << 8)
// END FreeBSD sys/dev/usb/quirk/usb_quirk.h

// Quirk tables, to which the embedder may add rows for devices the built-in
// ones leave out, each taking quirks of its own: TENDRIL_DEV_QUIRK_*, and the
// TENDRIL_HID_QUIRK_*, TENDRIL_MSC_QUIRK_*, TENDRIL_SERIAL_QUIRK_*, and
// TENDRIL_NET_QUIRK_* of the class drivers' headers.
#define TENDRIL_QUIRKS_DEVICE 0
#define TENDRIL_QUIRKS_HID 1
#define TENDRIL_QUIRKS_MSC 2
#define TENDRIL_QUIRKS_SERIAL 3
#define TENDRIL_QUIRKS_NET 4

// Among a row's quirks: the row matches every product of its vendor rather
// than its product alone.
#define TENDRIL_QUIRK_EVERY_PRODUCT ((uint32_t)1 << 31)

// A quirk table row: the devices of its IDs whose bcdDevice lies from bcd_min
// to bcd_max take its quirks.
struct tendril_quirk {
    uint16_t vendor;
    uint16_t product;
    uint16_t bcd_min;
    uint16_t bcd_max;
    uint32_t quirks;
};

// Rows the embedder adds to a quirk table, which it keeps valid, with the list
// itself, for as long as the library runs.
struct tendril_quirk_list {
    const struct tendril_quirk *rows;
    size_t count;
    struct tendril_quirk_list *next;
};

// Adds rows to quirk table `table`, for the devices enumerated, and the
// interfaces probed, from then on, their quirks joining those of the built-in
// rows that match. Adding the same list again does nothing. Not while any
// controller's tendril_hc_poll() runs. TENDRIL_ERR_INVALID for an unknown
// table, or a list another table has.
int tendril_quirks_add(int table, struct tendril_quirk_list *list);

struct tendril_hc *tendril_device_hc(struct tendril_device *dev);
struct tendril_device *tendril_device_parent(struct tendril_device *dev);
// Port on the parent hub, or on the root hub, counting from 1.
uint8_t tendril_device_port(struct tendril_device *dev);
// Number of hubs between the device and the root hub.
size_t tendril_device_depth(struct tendril_device *dev);
int tendril_device_speed(struct tendril_device *dev);
uint8_t tendril_device_address(struct tendril_device *dev);
uint32_t tendril_device_quirks(struct tendril_device *dev);
bool tendril_device_gone(struct tendril_device *dev);
const struct tendril_device_descriptor *tendril_device_descriptor(struct tendril_device *dev);
// Configuration `index`, with all of its subordinate descriptors.
const struct tendril_config_descriptor *tendril_device_config_descriptor(
    struct tendril_device *dev,
    size_t index
);
// The active configuration, or NULL if unconfigured.
const struct tendril_config_descriptor *tendril_device_active_config(struct tendril_device *dev);
// Why enumeration left a device unconfigured, or a hub unused:
// TENDRIL_ERR_NO_POWER where its port cannot power it, or a bus-powered hub
// sits behind another; TENDRIL_ERR_UNSUPPORTED where no configuration is
// usable, or a hub sits behind five others; else the error SET_CONFIGURATION
// failed with. TENDRIL_OK where it is configured, or left so on purpose.
int tendril_device_config_status(struct tendril_device *dev);
const struct tendril_bos_descriptor *tendril_device_bos(struct tendril_device *dev);
// UTF-8 strings read at enumeration, or NULL.
const char *tendril_device_manufacturer(struct tendril_device *dev);
const char *tendril_device_product(struct tendril_device *dev);
const char *tendril_device_serial(struct tendril_device *dev);
struct tendril_device *tendril_device_child(struct tendril_device *hub, uint8_t port);
size_t tendril_device_num_ports(struct tendril_device *hub);
struct tendril_endpoint *tendril_device_ep0(struct tendril_device *dev);
size_t tendril_device_num_interfaces(struct tendril_device *dev);
struct tendril_interface *tendril_device_interface(struct tendril_device *dev, size_t index);
struct tendril_interface *tendril_device_find_interface(
    struct tendril_device *dev,
    uint8_t number
);

// Keeps the device structure valid past its removal.
void tendril_device_ref(struct tendril_device *dev);
void tendril_device_unref(struct tendril_device *dev);

// Selects configuration `value`, or unconfigures the device for 0, rebinding
// drivers. `done` is called once finished. A value no configuration has fails
// with TENDRIL_ERR_INVALID, leaving the device as it was.
int tendril_device_set_configuration(
    struct tendril_device *dev,
    uint8_t value,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Reads string descriptor `index` as UTF-8, in US English where the device
// lists it, and in its first language otherwise. TENDRIL_ERR_UNSUPPORTED for a
// device that lists no language, or has TENDRIL_DEV_QUIRK_NO_STRINGS.
int tendril_device_read_string(
    struct tendril_device *dev,
    uint8_t index,
    char *buf,
    size_t size,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Resets a device without taking it away: what is outstanding on it fails with
// TENDRIL_ERR_RESET, its port is reset, and the device is addressed again,
// checked to be the same by its descriptor and serial number, and put back in
// its configuration and alternate settings, its drivers keeping their state
// and putting back the device's through their reset() hooks. Transfers
// submitted meanwhile wait for it. `done` is called once finished; a device
// that comes back as another one, cannot be put back as it was, or has a
// driver without the hook or refusing, is taken away and enumerated anew,
// `done` receiving TENDRIL_ERR_NO_DEVICE. Hubs are refused.
int tendril_device_reset(
    struct tendril_device *dev,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Selectively suspends a device, arming its remote wakeup if `remote_wake` and
// the device supports it. Drivers stop their transfers first, through their
// suspend() hooks, and a hub can only be suspended once all its children are.
// `done` is called once finished. Transfers to a suspended device fail with
// TENDRIL_ERR_SUSPENDED.
int tendril_device_suspend(
    struct tendril_device *dev,
    bool remote_wake,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Resumes a suspended device, resuming its suspended hubs first.
int tendril_device_resume(
    struct tendril_device *dev,
    void (*done)(void *ctx, int status),
    void *ctx
);

bool tendril_device_suspended(struct tendril_device *dev);
// Whether the active configuration supports remote wakeup.
bool tendril_device_can_wake(struct tendril_device *dev);

// Sets the idle policy, 0 (off) at first: a device no driver claimed an
// interface of, and that is no hub, is suspended once it has had no transfer
// for `ms` milliseconds, without remote wakeup, and resumed for the next
// transfer submitted to it, which waits for the resume rather than failing
// with TENDRIL_ERR_SUSPENDED, as do tendril_device_set_configuration(),
// tendril_interface_set_alt(), and tendril_device_reset(). Each controller
// takes it up at its next tendril_hc_poll(); not to be called while any runs.
void tendril_set_idle_suspend(uint32_t ms);

// Interfaces

struct tendril_device *tendril_interface_device(struct tendril_interface *intf);
// The descriptor of the current alternate setting.
const struct tendril_interface_descriptor *tendril_interface_descriptor(
    struct tendril_interface *intf
);
// The descriptors of the current alternate setting: its interface descriptor
// and everything following up to the next interface or interface association
// descriptor.
const uint8_t *tendril_interface_descriptors(struct tendril_interface *intf, size_t *size);
// The interface association covering this interface, or NULL.
const struct tendril_interface_assoc_descriptor *tendril_interface_association(
    struct tendril_interface *intf
);
size_t tendril_interface_num_alts(struct tendril_interface *intf);
const struct tendril_interface_descriptor *tendril_interface_alt_descriptor(
    struct tendril_interface *intf,
    size_t index
);
size_t tendril_interface_num_endpoints(struct tendril_interface *intf);
struct tendril_endpoint *tendril_interface_endpoint(struct tendril_interface *intf, size_t index);
// The first endpoint of the current alternate setting of a type and direction.
struct tendril_endpoint *tendril_interface_find_endpoint(
    struct tendril_interface *intf,
    int type,
    int dir
);
void tendril_interface_set_data(struct tendril_interface *intf, void *data);
void *tendril_interface_data(struct tendril_interface *intf);

// Selects an alternate setting. Transfers on the interface's endpoints, those
// waiting for the device included, and clears of their halts, must have
// completed first. Where the device refuses the setting, the interface keeps
// the one it had, and the endpoint structures it had. TENDRIL_ERR_BUSY while
// the device is still being enumerated, or another change of the setting is
// under way, during which the interface's endpoints refuse transfers, clears,
// and streams with TENDRIL_ERR_BUSY.
int tendril_interface_set_alt(
    struct tendril_interface *intf,
    uint8_t alt,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Endpoints

struct tendril_device *tendril_endpoint_device(struct tendril_endpoint *ep);
const struct tendril_endpoint_descriptor *tendril_endpoint_descriptor(struct tendril_endpoint *ep);
const struct tendril_ss_ep_companion_descriptor *tendril_endpoint_companion(
    struct tendril_endpoint *ep
);
uint8_t tendril_endpoint_address(struct tendril_endpoint *ep);
int tendril_endpoint_type(struct tendril_endpoint *ep);
size_t tendril_endpoint_max_packet(struct tendril_endpoint *ep);
// Streams the endpoint supports, 0 if none.
size_t tendril_endpoint_max_streams(struct tendril_endpoint *ep);

// Clears a halt on the device and resets the endpoint's data toggle, after
// which the endpoint takes transfers again. A transfer failing with
// TENDRIL_ERR_STALL, TENDRIL_ERR_IO, or TENDRIL_ERR_BABBLE on a bulk or
// interrupt endpoint without streams halts it: those queued behind it, and
// those submitted before the halt is cleared, or while a clear is under way,
// fail with TENDRIL_ERR_HALTED, and the clear waits for those queued behind
// it. TENDRIL_ERR_BUSY while a clear is under way, while transfers are queued
// on an endpoint that is not halted, but for those of other streams, or while
// the device is still being enumerated.
int tendril_endpoint_clear_halt(
    struct tendril_endpoint *ep,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Gives bulk endpoints `streams` streams (IDs 1 to `streams`), shrunk to what
// the endpoints and controller support, in which case `*streams` is updated.
int tendril_endpoint_alloc_streams(
    struct tendril_endpoint **eps,
    size_t count,
    size_t *streams,
    void (*done)(void *ctx, int status),
    void *ctx
);

// Transfers

// A short packet ends the transfer with TENDRIL_ERR_SHORT.
#define TENDRIL_XFER_SHORT_NOT_OK ((uint32_t)1 << 0)
// End an OUT transfer that is a multiple of the packet size with a 0-byte
// packet.
#define TENDRIL_XFER_ZERO_PACKET ((uint32_t)1 << 1)
// `dma` is the bus address of `buffer`, contiguous and coherent.
#define TENDRIL_XFER_DMA ((uint32_t)1 << 2)
// Start isochronous packets as soon as possible, after those queued on the
// endpoint, instead of at `start_frame`.
#define TENDRIL_XFER_ISO_ASAP ((uint32_t)1 << 3)

struct tendril_iso_packet {
    size_t length;
    size_t actual;
    int status;
};

struct tendril_transfer_internal {
    struct tendril_list node;
    struct tendril_work done;
    struct tendril_timer timeout;
    struct tendril_hc *hc;
    void *hcd;
    uintptr_t hcd_data[6];
    struct tendril_dma_segment *segments;
    size_t num_segments;
    struct tendril_dma_segment segment;
    void *bounce;
    uint64_t bounce_dma;
    size_t bounce_size;
    size_t mapped;
    int cancel_status;
    int state;
};

struct tendril_transfer {
    struct tendril_endpoint *endpoint;
    // Control transfers only.
    struct tendril_setup setup;
    void *buffer;
    size_t length;
    uint64_t dma;
    uint32_t flags;
    uint32_t timeout_ms;
    uint16_t stream;
    // Isochronous packets, laid out back to back in `buffer`.
    size_t num_iso_packets;
    struct tendril_iso_packet *iso_packets;
    // As tendril_hc_frame_number() counts. Submission sets it to the frame the
    // transfer starts in, which xHCI can only estimate with
    // TENDRIL_XFER_ISO_ASAP.
    uint32_t start_frame;
    void (*callback)(struct tendril_transfer *xfer);
    void *context;
    // Results
    int status;
    size_t actual;
    struct tendril_transfer_internal internal;
};

void tendril_transfer_init(struct tendril_transfer *xfer, struct tendril_endpoint *ep);
int tendril_transfer_submit(struct tendril_transfer *xfer);
// Completes the transfer with TENDRIL_ERR_CANCELLED, asynchronously.
void tendril_transfer_cancel(struct tendril_transfer *xfer);
// Submits the transfer and calls tendril_hc_poll() until it completes.
int tendril_transfer_run(struct tendril_transfer *xfer);
bool tendril_transfer_done(struct tendril_transfer *xfer);

// Synchronous control transfer on endpoint 0, by tendril_transfer_run().
int tendril_control(
    struct tendril_device *dev,
    uint8_t request_type,
    uint8_t request,
    uint16_t value,
    uint16_t index,
    void *data,
    size_t length,
    size_t *actual,
    uint32_t timeout_ms
);

// Drivers

struct tendril_driver {
    const char *name;
    // Offered each unclaimed interface of a configured device; true claims it.
    bool (*probe)(struct tendril_interface *intf);
    // Whether the driver is still setting up an interface it probed and
    // claimed, until the interface is usable or given up on. Called by
    // tendril_hc_ready() with the controller's lock held, so it must not call
    // into the library. A driver without it is never busy.
    bool (*busy)(struct tendril_interface *intf);
    // The claimed interface is going away; its transfers have all completed.
    void (*disconnect)(struct tendril_interface *intf);
    // A device finished configuration, or was there when the driver was
    // registered, after its interfaces were offered.
    void (*device_added)(struct tendril_device *dev);
    // A device the driver was told of is going away, after its interfaces were
    // disconnected.
    void (*device_removed)(struct tendril_device *dev);
    // The device is being suspended: the driver stops submitting on the
    // interface, after which the core cancels whatever is still outstanding on
    // its endpoints. False refuses, failing the suspend with TENDRIL_ERR_BUSY.
    // A device bound to a driver without this hook cannot be suspended.
    bool (*suspend)(struct tendril_interface *intf);
    // The device resumed, or its suspend failed after suspend() was called, in
    // which case transfers left outstanding may still be in flight.
    void (*resume)(struct tendril_interface *intf);
    // A device resumed because it signalled remote wakeup, after the resume()
    // hooks ran.
    void (*device_woke)(struct tendril_device *dev);
    // The device on a port could not be enumerated, or kept getting lost, and
    // the port was given up on until the device is unplugged: `hub` is NULL
    // for a root port, and `status` the last error.
    void (*port_failed)(
        struct tendril_hc *hc,
        struct tendril_device *hub,
        uint8_t port,
        int status
    );
    // The device was reset with tendril_device_reset(), which put it back in
    // its configuration and alternate settings but not in the state that the
    // driver set with its class's requests: true has the driver go on with the
    // interface, having set that state again or needing none. False, or no
    // hook, has the device taken away and enumerated anew. Transfers submitted
    // from here go once the reset is over.
    bool (*reset)(struct tendril_interface *intf);
    struct tendril_driver *next;
};

// Serialised with every controller's tendril_hc_poll(), whose next call offers
// the driver the devices already present.
void tendril_driver_register(struct tendril_driver *driver);
// Claims an interface besides the one probed, such as a CDC data interface.
bool tendril_interface_claim(struct tendril_interface *intf, struct tendril_driver *driver);

#ifdef __cplusplus
}
#endif

#endif
