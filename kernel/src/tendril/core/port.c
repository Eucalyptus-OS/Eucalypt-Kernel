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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/usb.h (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2008 Hans Petter Selasky. All rights reserved.
 * Copyright (c) 1998 The NetBSD Foundation, Inc. All rights reserved.
 * Copyright (c) 1998 Lennart Augustsson. All rights reserved.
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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/usb_request.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 1998 The NetBSD Foundation, Inc. All rights reserved.
 * Copyright (c) 1998 Lennart Augustsson. All rights reserved.
 * Copyright (c) 2008-2020 Hans Petter Selasky. All rights reserved.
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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/usb_hub.h (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/usb_hub.c (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 1998 The NetBSD Foundation, Inc. All rights reserved.
 * Copyright (c) 1998 Lennart Augustsson. All rights reserved.
 * Copyright (c) 2008-2022 Hans Petter Selasky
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

#ifdef __cplusplus
#   error "This file is C, not C++."
#endif

// Port state machine, shared by root and external hubs. It only runs from work
// items, which one tendril_hc_poll() dispatches at a time, so it needs the
// lock only around the work and timer lists.

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/spec.h>
#include <tendril/tendril.h>

#include "../core.h"

// BEGIN FreeBSD sys/dev/usb/usb.h, usb_request.c
// USB 2.0 7.1.7.3 and 7.1.7.5 ask for at least 100 ms of debounce (TATTDB) and
// 10 ms of reset recovery (TRSTRCY); these are FreeBSD's longer
// USB_PORT_POWERUP_DELAY, USB_PORT_RESET_DELAY, and USB_PORT_RESET_RECOVERY,
// from its sys/dev/usb/usb.h (BSD-2-Clause), and its usbd_req_reset_port()
// timeout.
#define DEBOUNCE_MS 300
#define RESET_POLL_MS 50
#define RESET_TIMEOUT_MS 1000
#define RESET_RECOVERY_MS 20
// END FreeBSD sys/dev/usb/usb.h, usb_request.c
#define DEBOUNCE_STEP_MS 25
#define DEBOUNCE_MAX_MS 1500
#define SS_ENABLE_WAIT_MS 100
// USB 3.2 revision 1.1, Table 7-12: tPollingLFPSTimeout, 360 ms, which 7.5
// lets run 50% over.
#define POLLING_MAX_MS 540
// USB 2.0 Connect Timing ECN, Table 7-14: TSVLD_CON_PWD, how long a device may
// take to connect once its port has power.
#define CONNECT_MAX_MS 1000
// BEGIN FreeBSD sys/dev/usb/usb_hub.h
// FreeBSD's USB_RESTART_MAX, from its sys/dev/usb/usb_hub.h (BSD-2-Clause).
#define MAX_RESTARTS 5
// END FreeBSD sys/dev/usb/usb_hub.h
#define RETRY_DELAY_MS 100
#define MAX_ATTEMPTS 3
// USB 2.0 7.1.7.6: a device is suspended within 10 ms of its bus going idle,
// and EHCI 1.0 4.3.1 wants those 10 ms to pass before a resume.
#define SUSPEND_POLL_MS 2
#define SUSPEND_SETTLE_MS 10
#define SUSPEND_TIMEOUT_MS 100
// BEGIN FreeBSD sys/dev/usb/usb_hub.c, usb.h
// USB 2.0 7.1.7.7: resume signalling lasts 20 ms, then TRSMRCY gives the
// device at least 10 ms; FreeBSD's sys/dev/usb/usb_hub.c (BSD-2-Clause,
// usb_dev_resume_peer) waits 20 ms before a resume and gives the device
// USB_PORT_RESUME_DELAY, from its sys/dev/usb/usb.h, after it.
#define RESUME_DELAY_MS 20
#define RESUME_RECOVERY_MS 40
// END FreeBSD sys/dev/usb/usb_hub.c, usb.h
#define RESUME_POLL_MS 5
#define RESUME_TIMEOUT_MS 500

#define OP_NONE 0
#define OP_KICK 1
#define OP_STATUS 2
#define OP_CLEAR 3
#define OP_RESET 4
#define OP_RESET_STATUS 5
#define OP_RESET_CLEAR 6
#define OP_DISABLE 7
#define OP_ENUM_START 8
#define OP_PM_START 9
#define OP_SUSPEND 10
#define OP_SUSPEND_STATUS 11
#define OP_RESUME 12
#define OP_RESUME_STATUS 13
#define OP_RESUME_CLEAR 14
#define OP_INDICATOR 15
#define OP_POWER 16
#define OP_REARM 17
#define OP_QUIET 18

// While a port reports an over-current, it is looked at again this often.
#define OVER_CURRENT_POLL_MS 1000
// A port is given its power back at once REPOWER_BURST times, then after a
// minute, doubling up to an hour, the count starting again once the port has
// kept the power given back for REPOWER_CALM_MS.
#define REPOWER_BURST 3
#define REPOWER_CALM_MS 600000
// A port's failures count in a row while each comes within RESTART_CALM_MS of
// the one before.
#define RESTART_CALM_MS 600000
#define REPOWER_DELAY_MS 60000
#define REPOWER_DELAY_MAX_MS 3600000

// Port indicator selectors (USB 2.0 11.24.2.7.1.10).
#define INDICATOR_AUTOMATIC 0
#define INDICATOR_AMBER 1

static struct tendril_hc *port_hc(struct tendril_port *port) {
    return port->hub->hc;
}

static const char *port_name(struct tendril_port *port, char *buf, size_t size) {
    struct tendril_device *hub = port->hub->dev;
    if (hub == NULL) {
        tendril_snprintf(buf, size, "root port %u", port->number);
    } else {
        tendril_snprintf(buf, size, "hub %u port %u", hub->address, port->number);
    }
    return buf;
}

static const struct {
    uint16_t bit;
    uint8_t feature;
} change_bits[] = {
    { TENDRIL_PORT_STAT_C_CONNECTION, TENDRIL_PORT_FEAT_C_CONNECTION },
    { TENDRIL_PORT_STAT_C_ENABLE, TENDRIL_PORT_FEAT_C_ENABLE },
    { TENDRIL_PORT_STAT_C_SUSPEND, TENDRIL_PORT_FEAT_C_SUSPEND },
    { TENDRIL_PORT_STAT_C_OVER_CURRENT, TENDRIL_PORT_FEAT_C_OVER_CURRENT },
    { TENDRIL_PORT_STAT_C_RESET, TENDRIL_PORT_FEAT_C_RESET },
    { TENDRIL_PORT_STAT_C_BH_RESET, TENDRIL_PORT_FEAT_C_BH_RESET },
    { TENDRIL_PORT_STAT_C_LINK_STATE, TENDRIL_PORT_FEAT_C_LINK_STATE },
    { TENDRIL_PORT_STAT_C_CONFIG_ERROR, TENDRIL_PORT_FEAT_C_CONFIG_ERROR }
};

static int link_state(struct tendril_port *port) {
    return (port->st.status & TENDRIL_SS_PORT_STAT_LINK_STATE_MASK)
        >> TENDRIL_SS_PORT_STAT_LINK_STATE_SHIFT;
}

static bool connected(struct tendril_port *port) {
    return (port->st.status & TENDRIL_PORT_STAT_CONNECTION) != 0;
}

static bool enabled(struct tendril_port *port) {
    return (port->st.status & TENDRIL_PORT_STAT_ENABLE) != 0;
}

static bool in_reset(struct tendril_port *port) {
    return (port->st.status & TENDRIL_PORT_STAT_RESET) != 0;
}

// The link carries traffic again: out of U3, or out of USB 2.0 suspend.
static bool link_active(struct tendril_port *port) {
    if (port->superspeed) {
        int ls = link_state(port);
        return ls == TENDRIL_SS_LINK_U0 || ls == TENDRIL_SS_LINK_U1
            || ls == TENDRIL_SS_LINK_U2;
    }
    return enabled(port) && (port->st.status & TENDRIL_PORT_STAT_SUSPEND) == 0;
}

static bool link_suspended(struct tendril_port *port) {
    if (port->superspeed) {
        return link_state(port) == TENDRIL_SS_LINK_U3;
    }
    return (port->st.status & TENDRIL_PORT_STAT_SUSPEND) != 0;
}

static uint64_t elapsed_ms(uint64_t since) {
    return (tendril_now() - since) / NS_PER_MS;
}

// Counts a failure of the device on the port; whether it is one too many.
static bool restart_limit(struct tendril_port *port) {
    if (port->restarts != 0 && elapsed_ms(port->restart_last) >= RESTART_CALM_MS) {
        port->restarts = 0;
    }
    port->restart_last = tendril_now();
    return ++port->restarts > MAX_RESTARTS;
}

static void queue_op(struct tendril_port *port, int op) {
    struct tendril_hc *hc = port_hc(port);
    port->op = op;
    hc_lock(hc);
    tendril_queue_work(hc, &port->async.work);
    hc_unlock(hc);
}

static void handle_enum_failure(struct tendril_port *port);

// Answers the device layer's suspend or resume request.
static void pm_complete(struct tendril_port *port, int status) {
    struct tendril_hc *hc = port_hc(port);
    struct tendril_async *async = port->pm_async;
    if (async != NULL && port->pm_request == PORT_PM_NONE) {
        port->pm_async = NULL;
        hc_lock(hc);
        tendril_async_complete(hc, async, status);
        hc_unlock(hc);
    }
}

// Ends a run of the state machine. Deferred events are handled now, unless the
// port waits on a timer or for the enumeration slot.
static void port_idle(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);

    port->op = OP_NONE;
    if (hc->removing || port->hub->stopping) {
        port->busy = false;
        port->pm_request = PORT_PM_NONE;
        pm_complete(port, TENDRIL_ERR_NO_DEVICE);
        return;
    }
    if (port->enum_failed) {
        port->enum_failed = false;
        handle_enum_failure(port);
        return;
    }
    if (port->rearm) {
        port->rearm = false;
        port->op = OP_REARM;
        port->hub->ops->set_feature(
            port, PORT_FEATURE(TENDRIL_PORT_FEAT_LINK_STATE, TENDRIL_SS_LINK_RX_DETECT)
        );
        return;
    }
    if (port->kick) {
        queue_op(port, OP_KICK);
        return;
    }
    if (port->pm_request != PORT_PM_NONE) {
        queue_op(port, OP_PM_START);
        return;
    }
    port->busy = false;
}

static void port_wait(struct tendril_port *port, uint64_t ms) {
    struct tendril_hc *hc = port_hc(port);
    port->op = OP_NONE;
    hc_lock(hc);
    tendril_timer_arm(hc, &port->timer, ms * NS_PER_MS);
    hc_unlock(hc);
}

static void start_status(struct tendril_port *port, int op) {
    port->kick = false;
    port->op = op;
    port->hub->ops->get_status(port);
}

// Clears the next pending change bit; false if none are left.
static bool clear_next(struct tendril_port *port, int op) {
    for (size_t i = 0; i < ARRAY_SIZE(change_bits); i++) {
        if ((port->st.change & change_bits[i].bit) != 0) {
            port->st.change &= ~change_bits[i].bit;
            port->op = op;
            port->hub->ops->clear_feature(port, change_bits[i].feature);
            return true;
        }
    }
    return false;
}

static void disconnect_device(struct tendril_port *port) {
    struct tendril_device *dev = port->device;
    if (dev != NULL) {
        port->device = NULL;
        tendril_device_disconnect(dev);
    }
}

// Whether the port has an indicator the host sets: a USB 2.0 hub's that says
// so (USB 2.0 11.5.3), the bit being reserved in a SuperSpeed hub's.
static bool has_indicator(struct tendril_port *port) {
    return port->hub->dev != NULL && !port->hub->superspeed
        && (port->hub->characteristics & TENDRIL_HUB_CHAR_PORTIND) != 0;
}

static void set_indicator(struct tendril_port *port, int selector) {
    port->op = OP_INDICATOR;
    port->amber = selector == INDICATOR_AMBER;
    port->hub->ops->set_feature(port, PORT_FEATURE(TENDRIL_PORT_FEAT_INDICATOR, selector));
}

static void give_up(struct tendril_port *port, int status) {
    char name[32];
    LOG_WARN("%s: giving up on the device", port_name(port, name, sizeof(name)));
    port->state = PORT_DISABLED;
    tendril_notify_port_failed(port, status);
    port->op = OP_DISABLE;
    if (port->superspeed) {
        // Without the SuperSpeed link, the device comes up on USB 2.0 (USB 3.2
        // revision 1.1, 7.5.1).
        port->ss_off = true;
        port->hub->ops->set_feature(
            port, PORT_FEATURE(TENDRIL_PORT_FEAT_LINK_STATE, TENDRIL_SS_LINK_DISABLED)
        );
        return;
    }
    port->hub->ops->clear_feature(port, TENDRIL_PORT_FEAT_ENABLE);
}

// The hub's SuperSpeed ports given up on, all of them for 0.
static void rearm_hub(struct tendril_hub *hub, size_t number) {
    for (size_t i = 0; hub->ports != NULL && i < hub->num_ports; i++) {
        struct tendril_port *p = &hub->ports[i];
        if (p->ss_off && (number == 0 || p->number == number)) {
            p->ss_off = false;
            p->rearm = true;
            tendril_port_kick(p);
        }
    }
}

// Whether two hubs sit at the same place below the root, as the two halves of
// a USB 3 hub do, whose root ports are of either kind.
static bool same_place(const struct tendril_device *a, const struct tendril_device *b) {
    if (a->depth != b->depth) {
        return false;
    }
    for (; a->parent != NULL && b->parent != NULL; a = a->parent, b = b->parent) {
        if (a->port->number != b->port->number) {
            return false;
        }
    }
    return true;
}

// A USB 2.0 port lost its device, which may have come up there from a
// SuperSpeed port given up on, its pair: the root hub's SuperSpeed ports for a
// root port, and for a hub's, that of the same number on the SuperSpeed hub at
// the same place. Those see a device again from Rx.Detect (USB 3.2 revision
// 1.1, 7.5.1.1.2).
static void rearm_superspeed(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);
    struct tendril_device *from = port->hub->dev;
    struct tendril_list *it;
    hc_lock(hc);
    if (from == NULL) {
        rearm_hub(&hc->root, 0);
    }
    LIST_FOR_EACH(it, &hc->devices) {
        struct tendril_device *dev = CONTAINER_OF(it, struct tendril_device, node);
        if (from != NULL && !dev->gone && dev->hub != NULL && dev->hub->superspeed
         && same_place(dev, from)) {
            rearm_hub(dev->hub, port->number);
        }
    }
    hc_unlock(hc);
}

static void retry_later(struct tendril_port *port, int status) {
    port->attempts++;
    if (port->attempts >= MAX_ATTEMPTS) {
        give_up(port, status);
        return;
    }
    port->state = PORT_WAIT_ENUM;
    port_wait(port, RETRY_DELAY_MS);
}

// Enumeration slot: one device at a time may sit at the default address.

static void start_reset(struct tendril_port *port);

static void enum_request(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);
    bool start = false;

    port->state = PORT_WAIT_ENUM;
    hc_lock(hc);
    // The port may hold the slot still, from its last enumeration.
    if (hc->enum_port == NULL || (hc->enum_port == port && hc->enum_dev == NULL)) {
        hc->enum_port = port;
        start = true;
    } else {
        list_add_tail(&hc->enum_queue, &port->enum_node);
    }
    hc_unlock(hc);
    if (start) {
        start_reset(port);
    }
}

// With the lock held.
static void enum_release_locked(struct tendril_hc *hc) {
    hc->enum_port = NULL;
    hc->enum_dev = NULL;
    if (!list_empty(&hc->enum_queue)) {
        struct tendril_port *next = CONTAINER_OF(
            hc->enum_queue.next, struct tendril_port, enum_node
        );
        list_del(&next->enum_node);
        hc->enum_port = next;
        next->op = OP_ENUM_START;
        tendril_queue_work(hc, &next->async.work);
    }
}

static void release_slot(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);
    hc_lock(hc);
    if (hc->enum_port == port && hc->enum_dev == NULL) {
        enum_release_locked(hc);
    }
    hc_unlock(hc);
}

void tendril_enum_release_dev(struct tendril_device *dev) {
    struct tendril_hc *hc = dev->hc;
    hc_lock(hc);
    if (hc->enum_dev == dev) {
        enum_release_locked(hc);
    }
    hc_unlock(hc);
}

// Status checks in the stable states

// A SuperSpeed link in Polling is training with a device the hub does not
// report as connected yet (USB 3.2 revision 1.1, 7.5.4), so the port is looked
// at again until the link leaves Polling or one Polling.LFPS run is over.
static bool link_training(struct tendril_port *port) {
    if (!port->superspeed || link_state(port) != TENDRIL_SS_LINK_POLLING) {
        port->polling = false;
        return false;
    }
    if (!port->polling) {
        port->polling = true;
        port->polling_start = tendril_now();
    }
    return elapsed_ms(port->polling_start) < POLLING_MAX_MS;
}

// Whether the port has no power, which an over-current, of its own, of its
// gang, or of the whole hub, took away (USB 2.0 11.12.5).
static bool unpowered(struct tendril_port *port) {
    uint16_t bit = port->superspeed ? TENDRIL_SS_PORT_STAT_POWER : TENDRIL_PORT_STAT_POWER;
    return (port->st.status & bit) == 0;
}

// Gives the port its power back, as USB 2.0 11.12.5 has the host do once the
// over-current is over, at once the first few times, and then after longer and
// longer, as a short that persists keeps tripping it.
static void repower(struct tendril_port *port) {
    char name[32];

    if (port->repowers >= REPOWER_BURST && !port->repower_due) {
        size_t shift = MIN(port->repowers - REPOWER_BURST, (size_t)6);
        uint64_t delay = MIN((uint64_t)REPOWER_DELAY_MS << shift, (uint64_t)REPOWER_DELAY_MAX_MS);
        port->repower_due = true;
        port->state = PORT_OVER_CURRENT;
        port_wait(port, delay);
        return;
    }
    LOG_INFO("%s: powering the port again", port_name(port, name, sizeof(name)));
    port->repower_due = false;
    port->repowers++;
    port->repower_last = tendril_now();
    port->state = PORT_POWERING;
    port->op = OP_POWER;
    port->hub->ops->set_feature(port, TENDRIL_PORT_FEAT_POWER);
}

static void evaluate(struct tendril_port *port) {
    uint16_t changes = port->changes;
    char name[32];

    bool over_current = (port->st.status & TENDRIL_PORT_STAT_OVER_CURRENT) != 0
                     || port->hub->over_current;
    if ((changes & TENDRIL_PORT_STAT_C_OVER_CURRENT) != 0 && over_current) {
        LOG_WARN("%s: over-current", port_name(port, name, sizeof(name)));
    }
    // Nothing is enumerated on a port with an over-current, nor without the
    // power that one took away, which comes back once the over-current is
    // over.
    if (over_current || unpowered(port)) {
        // A port that kept the power given back for REPOWER_CALM_MS before
        // losing it starts the count again.
        if (port->state != PORT_OVER_CURRENT && port->state != PORT_POWERING
         && elapsed_ms(port->repower_last) >= REPOWER_CALM_MS) {
            port->repowers = 0;
        }
        if (port->device != NULL) {
            disconnect_device(port);
        }
        // The device layer's request goes with the device, as the port is not
        // idle again for as long as the over-current lasts.
        port->pm_request = PORT_PM_NONE;
        pm_complete(port, TENDRIL_ERR_NO_DEVICE);
        port->attempts = 0;
        port->restarts = 0;
        port->config_failed = false;
        // Power coming back starts the link at Rx.Detect.
        port->ss_off = false;
        if (over_current) {
            port->state = PORT_OVER_CURRENT;
            port_wait(port, OVER_CURRENT_POLL_MS);
            return;
        }
        repower(port);
        return;
    }
    if (port->state == PORT_OVER_CURRENT || port->state == PORT_POWERING) {
        port->state = PORT_IDLE;
    }
    if ((changes & TENDRIL_PORT_STAT_C_CONFIG_ERROR) != 0
     && port->superspeed) {
        LOG_WARN("%s: link configuration error", port_name(port, name, sizeof(name)));
    }

    bool conn = connected(port);
    if ((changes & TENDRIL_PORT_STAT_C_CONNECTION) != 0 && !conn && !port->superspeed) {
        rearm_superspeed(port);
    }
    if ((changes & TENDRIL_PORT_STAT_C_CONNECTION) != 0 || !conn) {
        if (port->device != NULL) {
            LOG_INFO("%s: device disconnected", port_name(port, name, sizeof(name)));
            disconnect_device(port);
        }
        if (port->state != PORT_DEBOUNCE) {
            port->state = PORT_IDLE;
        }
        port->attempts = 0;
        port->restarts = 0;
        port->config_failed = false;
        // The indicator shown for a device given up on goes back to the hub's
        // own, and the port is looked at again.
        if (port->amber) {
            port->kick = true;
            set_indicator(port, INDICATOR_AUTOMATIC);
            return;
        }
    } else if (!port->superspeed && (changes & TENDRIL_PORT_STAT_C_ENABLE) != 0 && !enabled(port)
            && port->state == PORT_ATTACHED && port->device != NULL) {
        // BEGIN FreeBSD sys/dev/usb/usb_hub.c (and the condition above)
        // The hub disabled the port on its own, after a babble or a port
        // error: attach the device again, as FreeBSD's sys/dev/usb/usb_hub.c
        // (BSD-2-Clause, uhub_explore) does, a few times.
        disconnect_device(port);
        if (restart_limit(port)) {
            LOG_WARN("%s: port error, giving up", port_name(port, name, sizeof(name)));
            port->state = PORT_DISABLED;
        } else {
            LOG_INFO(
                "%s: port error, attaching the device again",
                port_name(port, name, sizeof(name))
            );
            port->state = PORT_IDLE;
        }
        // END FreeBSD sys/dev/usb/usb_hub.c
        if (port->state == PORT_DISABLED) {
            tendril_notify_port_failed(port, TENDRIL_ERR_IO);
            // Amber for a device given up on (USB 2.0 11.5.3), until it is
            // unplugged.
            if (has_indicator(port)) {
                set_indicator(port, INDICATOR_AMBER);
                return;
            }
        }
    } else if (port->superspeed && port->device != NULL) {
        int ls = link_state(port);
        if (ls == TENDRIL_SS_LINK_INACTIVE
         || ls == TENDRIL_SS_LINK_COMPLIANCE) {
            // Counted as the port errors above, the failures of a link that
            // keeps failing end with the device given up on.
            disconnect_device(port);
            if (restart_limit(port)) {
                LOG_WARN("%s: link failed", port_name(port, name, sizeof(name)));
                give_up(port, TENDRIL_ERR_IO);
                return;
            }
            LOG_INFO("%s: link failed, recovering", port_name(port, name, sizeof(name)));
            port->state = PORT_IDLE;
        }
    } else if (port->state == PORT_SUSPENDED && port->device != NULL && !enabled(port)
            && !link_suspended(port)) {
        LOG_INFO(
            "%s: suspended device lost, enumerating it again",
            port_name(port, name, sizeof(name))
        );
        disconnect_device(port);
        port->state = PORT_IDLE;
    }

    switch (port->state) {
        case PORT_IDLE: {
            if (!conn && link_training(port)) {
                port->kick = true;
                port_wait(port, DEBOUNCE_STEP_MS);
                return;
            }
            if (conn) {
                // The device waited for, if any, has connected.
                struct tendril_hc *hc = port_hc(port);
                hc_lock(hc);
                tendril_timer_cancel(hc, &port->connect_wait);
                hc_unlock(hc);
                port->state = PORT_DEBOUNCE;
                port->debounce_start = tendril_now();
                port->debounce_first = port->debounce_start;
                port_wait(port, DEBOUNCE_STEP_MS);
                return;
            }
            break;
        }
        case PORT_DEBOUNCE: {
            if (!conn) {
                port->state = PORT_IDLE;
                break;
            }
            if ((changes & TENDRIL_PORT_STAT_C_CONNECTION) != 0) {
                if (elapsed_ms(port->debounce_first) > DEBOUNCE_MAX_MS) {
                    LOG_WARN("%s: connection never settled", port_name(port, name, sizeof(name)));
                    port->state = PORT_DISABLED;
                    break;
                }
                port->debounce_start = tendril_now();
            }
            if (elapsed_ms(port->debounce_start) >= DEBOUNCE_MS) {
                port->attempts = 0;
                port->config_failed = false;
                port->warm = false;
                if (port->superspeed) {
                    int ls = link_state(port);
                    port->warm = ls == TENDRIL_SS_LINK_INACTIVE
                              || ls == TENDRIL_SS_LINK_COMPLIANCE;
                }
                enum_request(port);
                return;
            }
            port_wait(port, DEBOUNCE_STEP_MS);
            return;
        }
        case PORT_SUSPENDED: {
            if (port->device != NULL && link_active(port)) {
                LOG_DEBUG("%s: remote wakeup", port_name(port, name, sizeof(name)));
                port->woke = true;
                port->state = PORT_RESUME_RECOVERY;
                port_wait(port, RESUME_RECOVERY_MS);
                return;
            }
            break;
        }
        default: {
            break;
        }
    }
    port_idle(port);
}

static void status_done(struct tendril_port *port) {
    if (port->async.status != TENDRIL_OK) {
        if (port->async.status != TENDRIL_ERR_NO_DEVICE) {
            char name[32];
            LOG_WARN(
                "%s: status read failed: %s",
                port_name(port, name, sizeof(name)), tendril_status_str(port->async.status)
            );
        }
        port_idle(port);
        return;
    }
    port->changes = port->st.change;
    if (!clear_next(port, OP_CLEAR)) {
        evaluate(port);
    }
}

static void clear_done(struct tendril_port *port) {
    if (!clear_next(port, OP_CLEAR)) {
        evaluate(port);
    }
}

// Reset

static void device_reset_lost(struct tendril_port *port, int status) {
    port->device_reset = false;
    pm_complete(port, status);
    disconnect_device(port);
    port->state = PORT_IDLE;
    port->kick = true;
    port_idle(port);
}

// `why` says what went wrong where `status` alone would not.
static void reset_failed(struct tendril_port *port, int status, const char *why) {
    char name[32];
    LOG_WARN(
        "%s: reset failed: %s",
        port_name(port, name, sizeof(name)), why != NULL ? why : tendril_status_str(status)
    );
    release_slot(port);
    if (port->device_reset) {
        device_reset_lost(port, status);
        return;
    }
    retry_later(port, status);
}

static void issue_reset(struct tendril_port *port) {
    port->op = OP_RESET;
    port->hub->ops->set_feature(
        port, port->warm ? TENDRIL_PORT_FEAT_BH_RESET : TENDRIL_PORT_FEAT_RESET
    );
}

static void start_reset(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);

    if (port->hub->stopping || hc->removing) {
        release_slot(port);
        port_idle(port);
        return;
    }
    port->state = PORT_RESET;
    port->reset_start = tendril_now();
    // An enumeration failure left for the port to handle once idle is moot.
    port->enum_failed = false;
    // A device already in U0 takes a hot reset (USB 3.2 revision 1.1, 7.4.2).
    port->reset_issued = !port->superspeed || port->warm || port->device_reset;
    if (!port->reset_issued) {
        // USB3 ports enable themselves once the link trains.
        start_status(port, OP_RESET_STATUS);
        return;
    }
    issue_reset(port);
}

static void reset_complete(struct tendril_port *port) {
    char name[32];

    if (!connected(port)) {
        LOG_DEBUG("%s: device left during reset", port_name(port, name, sizeof(name)));
        release_slot(port);
        if (port->device_reset) {
            device_reset_lost(port, TENDRIL_ERR_NO_DEVICE);
            return;
        }
        port->state = PORT_IDLE;
        port_idle(port);
        return;
    }
    if (!enabled(port)) {
        // A hot reset that fails goes on as a warm reset (USB 3.2 revision
        // 1.1, 7.4.2): a port that does not go on by itself is given one.
        if (port->superspeed && !port->warm) {
            port->warm = true;
            port->reset_start = tendril_now();
            issue_reset(port);
            return;
        }
        reset_failed(port, TENDRIL_ERR_IO, "port not enabled");
        return;
    }
    port->warm = false;
    port->state = PORT_RECOVERY;
    port_wait(port, RESET_RECOVERY_MS);
}

static void reset_status_done(struct tendril_port *port) {
    if (port->async.status != TENDRIL_OK) {
        reset_failed(port, port->async.status, NULL);
        return;
    }

    bool done;
    if (!connected(port)) {
        done = true;
    } else if (!port->reset_issued) {
        done = enabled(port) && link_state(port) == TENDRIL_SS_LINK_U0;
        if (!done && elapsed_ms(port->reset_start) > SS_ENABLE_WAIT_MS) {
            int ls = link_state(port);
            port->warm = ls == TENDRIL_SS_LINK_INACTIVE
                      || ls == TENDRIL_SS_LINK_COMPLIANCE;
            port->reset_issued = true;
            port->reset_start = tendril_now();
            issue_reset(port);
            return;
        }
    } else {
        done = !in_reset(port)
            && (port->st.change & (TENDRIL_PORT_STAT_C_RESET | TENDRIL_PORT_STAT_C_BH_RESET)) != 0;
        // PORT_RESET cleared with the port enabled ends the reset (USB 2.0
        // 11.24.2.7.1.5), C_PORT_RESET or not.
        if (!done && !in_reset(port) && enabled(port)
         && elapsed_ms(port->reset_start) > 50) {
            done = true;
        }
    }

    if (!done) {
        if (elapsed_ms(port->reset_start) > RESET_TIMEOUT_MS) {
            reset_failed(port, TENDRIL_ERR_TIMEOUT, NULL);
            return;
        }
        port_wait(port, RESET_POLL_MS);
        return;
    }
    if (!clear_next(port, OP_RESET_CLEAR)) {
        reset_complete(port);
    }
}

static void reset_clear_done(struct tendril_port *port) {
    if (!clear_next(port, OP_RESET_CLEAR)) {
        reset_complete(port);
    }
}

// The device takes the enumeration slot over until it has its address again;
// one back at another speed is taken for another.
static void device_reset_done(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);
    struct tendril_device *dev = port->device;
    char name[32];

    if (dev == NULL || dev->speed != port->st.speed) {
        LOG_INFO("%s: device back at another speed", port_name(port, name, sizeof(name)));
        release_slot(port);
        device_reset_lost(port, TENDRIL_ERR_NO_DEVICE);
        return;
    }
    port->device_reset = false;
    port->state = PORT_ATTACHED;
    hc_lock(hc);
    hc->enum_dev = dev;
    hc_unlock(hc);
    pm_complete(port, TENDRIL_OK);
    port_idle(port);
}

void tendril_port_reenumerate(struct tendril_device *dev) {
    struct tendril_port *port = dev->port;
    struct tendril_hc *hc = port_hc(port);

    // A device taken away as it was reset, before it had its address back,
    // answers at the default one: its port keeps the slot until it has
    // disabled it, as after an enumeration that failed so.
    hc_lock(hc);
    bool unaddressed = hc->enum_dev == dev && hc->ops->device_address == NULL
                    && !port->superspeed;
    if (unaddressed) {
        hc->enum_dev = NULL;
    }
    bool busy = port->busy;
    port->busy = true;
    hc_unlock(hc);
    disconnect_device(port);
    port->state = PORT_IDLE;
    if (unaddressed) {
        port->enum_status = TENDRIL_ERR_IO;
        if (busy) {
            port->enum_failed = true;
            return;
        }
        handle_enum_failure(port);
        return;
    }
    hc_lock(hc);
    port->busy = busy;
    tendril_port_kick(port);
    hc_unlock(hc);
}

// Enumeration results

static void handle_enum_failure(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);
    hc_lock(hc);
    bool held = hc->enum_port == port && hc->enum_dev == NULL;
    hc_unlock(hc);
    // A device that failed before it had its address answers at the default
    // one, as the next device the slot goes to will: its port is disabled
    // first.
    if (held) {
        port->op = OP_QUIET;
        port->hub->ops->clear_feature(port, TENDRIL_PORT_FEAT_ENABLE);
        return;
    }
    if (port->enum_status == TENDRIL_ERR_NO_DEVICE) {
        port->state = PORT_IDLE;
        port->kick = true;
        port_idle(port);
        return;
    }
    retry_later(port, port->enum_status);
}

void tendril_enum_done(struct tendril_port *port, struct tendril_device *dev, int status) {
    struct tendril_hc *hc = port_hc(port);
    char name[32];

    // A device of the port that fails before it has its address hands the slot
    // back to the port, but where the controller addresses devices itself or
    // the port is a SuperSpeed one, whose devices have no default address.
    hc_lock(hc);
    if (status != TENDRIL_OK && hc->enum_dev == dev && port->device == dev
     && hc->ops->device_address == NULL && !port->superspeed) {
        hc->enum_dev = NULL;
    }
    hc_unlock(hc);
    tendril_enum_release_dev(dev);
    if (port->device != dev) {
        // Disconnected while enumerating; a status check already handled it.
        return;
    }
    if (status == TENDRIL_OK) {
        port->state = PORT_ATTACHED;
        port->attempts = 0;
        return;
    }

    LOG_WARN(
        "%s: enumeration failed: %s",
        port_name(port, name, sizeof(name)), tendril_status_str(status)
    );
    if (status != TENDRIL_ERR_NO_DEVICE) {
        tendril_hub_reset_tt(dev);
    }
    disconnect_device(port);
    port->enum_status = status;
    if (port->busy) {
        port->enum_failed = true;
        return;
    }
    port->busy = true;
    handle_enum_failure(port);
}

// Suspend and resume

static void pm_start(struct tendril_port *port) {
    int request = port->pm_request;
    port->pm_request = PORT_PM_NONE;

    if (request == PORT_PM_SUSPEND) {
        if (port->state != PORT_ATTACHED || port->device == NULL) {
            pm_complete(port, port->device == NULL ? TENDRIL_ERR_NO_DEVICE : TENDRIL_ERR_BUSY);
            port_idle(port);
            return;
        }
        port->state = PORT_SUSPENDING;
        port->pm_start = tendril_now();
        port->op = OP_SUSPEND;
        if (port->superspeed) {
            port->hub->ops->set_feature(
                port, PORT_FEATURE(TENDRIL_PORT_FEAT_LINK_STATE, TENDRIL_SS_LINK_U3)
            );
        } else {
            port->hub->ops->set_feature(port, TENDRIL_PORT_FEAT_SUSPEND);
        }
        return;
    }
    if (request == PORT_PM_RESUME) {
        if (port->state == PORT_ATTACHED) {
            // Remote wakeup got there first.
            pm_complete(port, TENDRIL_OK);
            port_idle(port);
            return;
        }
        if (port->state != PORT_SUSPENDED || port->device == NULL) {
            pm_complete(port, port->device == NULL ? TENDRIL_ERR_NO_DEVICE : TENDRIL_ERR_BUSY);
            port_idle(port);
            return;
        }
        port->state = PORT_RESUME_DELAY;
        port->woke = false;
        port_wait(port, RESUME_DELAY_MS);
        return;
    }
    // A reset, the one request left.
    if (port->state != PORT_ATTACHED || port->device == NULL) {
        pm_complete(port, port->device == NULL ? TENDRIL_ERR_NO_DEVICE : TENDRIL_ERR_BUSY);
        port_idle(port);
        return;
    }
    // The reset waits for the enumeration slot, as the device answers at the
    // default address once it is over.
    port->device_reset = true;
    port->warm = false;
    enum_request(port);
}

static void start_resume(struct tendril_port *port) {
    port->state = PORT_RESUMING;
    port->pm_start = tendril_now();
    port->op = OP_RESUME;
    if (port->superspeed) {
        port->hub->ops->set_feature(
            port, PORT_FEATURE(TENDRIL_PORT_FEAT_LINK_STATE, TENDRIL_SS_LINK_U0)
        );
    } else {
        port->hub->ops->clear_feature(port, TENDRIL_PORT_FEAT_SUSPEND);
    }
}

// A status read during a suspend or resume found the device gone: the usual
// checks take over.
static void pm_lost(struct tendril_port *port, int status) {
    pm_complete(port, status);
    port->state = PORT_ATTACHED;
    port->changes = port->st.change;
    if (!clear_next(port, OP_CLEAR)) {
        evaluate(port);
    }
}

static void suspend_status_done(struct tendril_port *port) {
    char name[32];

    if (port->async.status != TENDRIL_OK) {
        port->state = PORT_ATTACHED;
        pm_complete(port, port->async.status);
        port_idle(port);
        return;
    }
    if (!connected(port)
     || (port->st.change & TENDRIL_PORT_STAT_C_CONNECTION) != 0) {
        pm_lost(port, TENDRIL_ERR_NO_DEVICE);
        return;
    }
    if (link_suspended(port)) {
        port->state = PORT_SUSPENDED;
        port_wait(port, SUSPEND_SETTLE_MS);
        return;
    }
    if (elapsed_ms(port->pm_start) > SUSPEND_TIMEOUT_MS) {
        LOG_WARN("%s: the port did not suspend", port_name(port, name, sizeof(name)));
        pm_lost(port, TENDRIL_ERR_TIMEOUT);
        return;
    }
    port_wait(port, SUSPEND_POLL_MS);
}

static void resume_status_done(struct tendril_port *port) {
    char name[32];

    if (port->async.status != TENDRIL_OK) {
        port->state = PORT_SUSPENDED;
        pm_complete(port, port->async.status);
        port_idle(port);
        return;
    }
    if (!connected(port)
     || (port->st.change & TENDRIL_PORT_STAT_C_CONNECTION) != 0) {
        pm_lost(port, TENDRIL_ERR_NO_DEVICE);
        return;
    }
    if (link_active(port)) {
        port->changes = port->st.change;
        port->state = PORT_RESUME_RECOVERY;
        if (!clear_next(port, OP_RESUME_CLEAR)) {
            port_wait(port, RESUME_RECOVERY_MS);
        }
        return;
    }
    // OHCI 1.0a, HcRhPortStatus PES: a root port may read disabled until its
    // resume completes.
    bool lost = !port->superspeed && !enabled(port) && !link_suspended(port);
    if (lost || elapsed_ms(port->pm_start) > RESUME_TIMEOUT_MS) {
        // Not coming back: enumerate it again.
        LOG_WARN("%s: resume failed", port_name(port, name, sizeof(name)));
        pm_complete(port, lost ? TENDRIL_ERR_NO_DEVICE : TENDRIL_ERR_TIMEOUT);
        disconnect_device(port);
        port->state = PORT_IDLE;
        port->changes = port->st.change;
        if (!clear_next(port, OP_CLEAR)) {
            evaluate(port);
        }
        return;
    }
    port_wait(port, RESUME_POLL_MS);
}

static void resume_done(struct tendril_port *port) {
    struct tendril_device *dev = port->device;
    bool woke = port->woke;

    port->state = PORT_ATTACHED;
    port->woke = false;
    pm_complete(port, TENDRIL_OK);
    if (woke && dev != NULL) {
        tendril_device_woke(dev);
    }
    port_idle(port);
}

void tendril_port_pm(struct tendril_port *port, int request, struct tendril_async *async) {
    struct tendril_hc *hc = port_hc(port);
    hc_lock(hc);
    port->pm_request = request;
    port->pm_async = async;
    if (!port->busy) {
        port->busy = true;
        port->op = OP_PM_START;
        tendril_queue_work(hc, &port->async.work);
    }
    hc_unlock(hc);
}

// With the lock held.
bool tendril_port_idle(struct tendril_port *port) {
    return !port->busy && !tendril_timer_armed(&port->timer)
        && port->pm_request == PORT_PM_NONE;
}

// Event handlers

static void port_timer(struct tendril_work *work) {
    struct tendril_port *port = CONTAINER_OF(work, struct tendril_port, timer.work);
    struct tendril_hc *hc = port_hc(port);

    if (hc->removing || port->hub->stopping) {
        if (port->state == PORT_RESET || port->state == PORT_RECOVERY) {
            release_slot(port);
        }
        port_idle(port);
        return;
    }
    switch (port->state) {
        case PORT_DEBOUNCE: {
            start_status(port, OP_STATUS);
            break;
        }
        case PORT_WAIT_ENUM: {
            enum_request(port);
            break;
        }
        case PORT_RESET: {
            start_status(port, OP_RESET_STATUS);
            break;
        }
        case PORT_SUSPENDING: {
            start_status(port, OP_SUSPEND_STATUS);
            break;
        }
        case PORT_SUSPENDED: {
            // The suspend has settled.
            pm_complete(port, TENDRIL_OK);
            port_idle(port);
            break;
        }
        case PORT_RESUME_DELAY: {
            start_resume(port);
            break;
        }
        case PORT_OVER_CURRENT:
        case PORT_POWERING: {
            start_status(port, OP_STATUS);
            break;
        }
        case PORT_RESUMING: {
            start_status(port, OP_RESUME_STATUS);
            break;
        }
        case PORT_RESUME_RECOVERY: {
            resume_done(port);
            break;
        }
        case PORT_RECOVERY: {
            if (port->device_reset) {
                device_reset_done(port);
                break;
            }
            struct tendril_device *dev = tendril_device_alloc(hc, port, port->st.speed);
            if (dev == NULL) {
                release_slot(port);
                give_up(port, TENDRIL_ERR_NO_MEMORY);
                break;
            }
            port->device = dev;
            port->state = PORT_ENUM;
            hc_lock(hc);
            hc->enum_dev = dev;
            hc_unlock(hc);
            // Status checks may run during enumeration, to notice disconnects.
            port_idle(port);
            tendril_device_enumerate(dev);
            break;
        }
        default: {
            port_idle(port);
            break;
        }
    }
}

static void port_work(struct tendril_work *work) {
    struct tendril_port *port = CONTAINER_OF(work, struct tendril_port, async.work);

    switch (port->op) {
        case OP_KICK: {
            start_status(port, OP_STATUS);
            break;
        }
        case OP_STATUS: {
            status_done(port);
            break;
        }
        case OP_CLEAR: {
            clear_done(port);
            break;
        }
        case OP_RESET: {
            if (port->async.status != TENDRIL_OK) {
                reset_failed(port, port->async.status, NULL);
                break;
            }
            port_wait(port, RESET_POLL_MS);
            break;
        }
        case OP_RESET_STATUS: {
            reset_status_done(port);
            break;
        }
        case OP_RESET_CLEAR: {
            reset_clear_done(port);
            break;
        }
        case OP_ENUM_START: {
            start_reset(port);
            break;
        }
        case OP_PM_START: {
            if (port_hc(port)->removing || port->hub->stopping) {
                port_idle(port);
                break;
            }
            pm_start(port);
            break;
        }
        case OP_SUSPEND: {
            if (port->async.status != TENDRIL_OK) {
                port->state = PORT_ATTACHED;
                pm_complete(port, port->async.status);
                port_idle(port);
                break;
            }
            port_wait(port, SUSPEND_POLL_MS);
            break;
        }
        case OP_SUSPEND_STATUS: {
            suspend_status_done(port);
            break;
        }
        case OP_RESUME: {
            if (port->async.status != TENDRIL_OK) {
                port->state = PORT_SUSPENDED;
                pm_complete(port, port->async.status);
                port_idle(port);
                break;
            }
            port_wait(port, RESUME_POLL_MS);
            break;
        }
        case OP_RESUME_STATUS: {
            resume_status_done(port);
            break;
        }
        case OP_RESUME_CLEAR: {
            if (!clear_next(port, OP_RESUME_CLEAR)) {
                port_wait(port, RESUME_RECOVERY_MS);
            }
            break;
        }
        case OP_POWER: {
            if (port_hc(port)->removing || port->hub->stopping) {
                port_idle(port);
                break;
            }
            // USB 2.0 11.23.2.1: bPwrOn2PwrGood, for a root port at least the
            // settling time of USB 2.0 7.1.7.3.
            uint64_t ms = MAX((uint64_t)port->hub->power_on_delay_ms, (uint64_t)20);
            hc_lock(port_hc(port));
            tendril_port_powered(port, ms);
            hc_unlock(port_hc(port));
            port_wait(port, ms);
            break;
        }
        case OP_QUIET: {
            release_slot(port);
            handle_enum_failure(port);
            break;
        }
        case OP_DISABLE: {
            // A link left as it was needs no Rx.Detect.
            if (port->async.status != TENDRIL_OK) {
                port->ss_off = false;
            }
            // Amber for a device given up on (USB 2.0 11.5.3), until it is
            // unplugged.
            if (has_indicator(port) && port->state == PORT_DISABLED) {
                set_indicator(port, INDICATOR_AMBER);
                break;
            }
            port_idle(port);
            break;
        }
        default: {
            port_idle(port);
            break;
        }
    }
}

// Only the running out of the port's waits matters, to tendril_hc_settled()
// and tendril_hc_ready().
static void wait_over(struct tendril_work *work) {
    (void)work;
}

void tendril_port_init(struct tendril_port *port, struct tendril_hub *hub, size_t number) {
    memset(port, 0, sizeof(struct tendril_port));
    port->hub = hub;
    port->number = (uint8_t)number;
    port->superspeed = hub->superspeed;
    port->state = PORT_IDLE;
    tendril_async_init(&port->async, port_work);
    tendril_timer_init(&port->timer, port_timer);
    tendril_timer_init(&port->hold, wait_over);
    tendril_timer_init(&port->connect_wait, wait_over);
    list_init(&port->enum_node);
}

void tendril_port_powered(struct tendril_port *port, uint64_t extra_ms) {
    tendril_timer_arm(
        port_hc(port), &port->connect_wait, (CONNECT_MAX_MS + TDCNN_MS + extra_ms) * NS_PER_MS
    );
}

// With the lock held.
void tendril_port_kick(struct tendril_port *port) {
    port->kick = true;
    if (!port->busy) {
        port->busy = true;
        port->op = OP_KICK;
        tendril_queue_work(port_hc(port), &port->async.work);
    }
}

// Stops all activity on a port of a hub going away; the lock is held.
void tendril_port_stop(struct tendril_port *port) {
    struct tendril_hc *hc = port_hc(port);
    tendril_timer_cancel(hc, &port->timer);
    tendril_timer_cancel(hc, &port->hold);
    tendril_timer_cancel(hc, &port->connect_wait);
    if (list_linked(&port->enum_node)) {
        list_del(&port->enum_node);
    }
    if (hc->enum_port == port && hc->enum_dev == NULL) {
        enum_release_locked(hc);
    }
    // The device layer's request, which may be waiting on the timer or for the
    // enumeration slot, is answered now, as nothing else would answer it.
    struct tendril_async *async = port->pm_async;
    if (async != NULL) {
        port->pm_async = NULL;
        port->pm_request = PORT_PM_NONE;
        tendril_async_complete(hc, async, TENDRIL_ERR_NO_DEVICE);
    }
}
