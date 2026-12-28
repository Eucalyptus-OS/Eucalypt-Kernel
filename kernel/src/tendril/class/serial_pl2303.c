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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/serial/uplcom.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2001-2003, 2005 Shunsuke Akiyama <akiyama@jp.FreeBSD.org>.
 * All rights reserved.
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
 *
 * Copyright (c) 2001 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation by
 * Ichiro FUKUHARA (ichiro@ichiro.org).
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

#ifdef __cplusplus
#   error "This file is C, not C++."
#endif

// Prolific PL2303 serial adapters. Prolific publishes no protocol
// documentation: the chip types, the vendor requests, the rate divisor, and
// the status byte come from the clean-room specification. Line coding, the
// control lines, and break follow CDC PSTN 1.2.

#ifndef TENDRIL_NO_SERIAL

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/serial.h>
#include <tendril/spec.h>
#include <tendril/tendril.h>

#include "../core.h"
#include "serial.h"

#define PL2303_ORIGINAL 0
#define PL2303_HX 1
#define PL2303_HXD 2
#define PL2303_HXN 3
#define PL2303_TA 4
#define PL2303_TB 5

#define PL2303_VENDOR 0x01
#define PL2303_HXN_WRITE 0x80

// CDC PSTN 1.2, 6.3
#define PSTN_SET_LINE_CODING 0x20
#define PSTN_SET_CONTROL_LINE_STATE 0x22
#define PSTN_SEND_BREAK 0x23

#define PSTN_LINE_DTR ((uint32_t)1 << 0)
#define PSTN_LINE_RTS ((uint32_t)1 << 1)

#define DIVISOR_BASE ((uint32_t)384000000)
#define DIVISOR_FORM ((uint32_t)0x80000000)

// Bring-up of the original PL2303, HX, and HXD; reads' answers are ignored.
struct init_step {
    bool read;
    uint16_t value;
    uint16_t index;
};

static const struct init_step init_steps[] = {
    { true, 0x8484, 0 },
    { false, 0x0404, 0 },
    { true, 0x8484, 0 },
    { true, 0x8383, 0 },
    { true, 0x8484, 0 },
    { false, 0x0404, 1 },
    { true, 0x8484, 0 },
    { true, 0x8383, 0 },
    { false, 0, 1 },
    { false, 1, 0 }
};

// BEGIN FreeBSD sys/dev/usb/serial/uplcom.c
// Rates written as they are, and which rates each chip takes, follow FreeBSD's
// sys/dev/usb/serial/uplcom.c (BSD-2-Clause, uplcom_rates and
// uplcom_pre_param).
static const uint32_t listed_rates[] = {
    75, 150, 300, 600, 900, 1200, 1800, 2400, 3600, 4800, 7200, 9600, 14400,
    19200, 28800, 38400, 56000, 57600, 115200, 128000, 134400, 161280, 201600,
    230400, 268800, 403200, 460800, 614400, 806400, 921600, 1228800, 2457600,
    3000000, 6000000, 12000000
};
// END FreeBSD sys/dev/usb/serial/uplcom.c

static void put_le32(uint8_t p[static 4], uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static void vendor_read(struct serial_op *op, uint16_t value, uint16_t index) {
    tendril_serial_op_add(op, REQ_VENDOR_IN, PL2303_VENDOR, value, index, NULL, 1);
}

static void vendor_write(struct serial_op *op, uint16_t value, uint16_t index) {
    tendril_serial_op_add(op, REQ_VENDOR_OUT, PL2303_VENDOR, value, index, NULL, 0);
}

static void hxn_write(struct serial_op *op, uint16_t value, uint16_t index) {
    tendril_serial_op_add(op, REQ_VENDOR_OUT, PL2303_HXN_WRITE, value, index, NULL, 0);
}

// The chip, by bcdUSB and bcdDevice (clean-room specification). A USB 2.0
// one's TA, TB, or one of a release not listed is an HXN where it rejects the
// older request code, which setup tries.
void tendril_serial_pl2303_init(struct tendril_serial *port) {
    const struct tendril_device_descriptor *desc = &port->dev->desc;
    uint16_t bcd = tendril_le16(desc->bcd_device);
    int chip;

    if (desc->device_class == TENDRIL_CLASS_CDC || desc->max_packet_size0 != 64) {
        chip = PL2303_ORIGINAL;
    } else if (tendril_le16(desc->bcd_usb) != 0x0200) {
        chip = bcd == 0x0400 ? PL2303_HXD : PL2303_HX;
    } else {
        switch (bcd) {
            case 0x0300: {
                chip = PL2303_TA;
                break;
            }
            case 0x0500: {
                chip = PL2303_TB;
                break;
            }
            case 0x0100:
            case 0x0105:
            case 0x0305:
            case 0x0400:
            case 0x0405:
            case 0x0505:
            case 0x0600:
            case 0x0605:
            case 0x0700:
            case 0x0705:
            case 0x0905:
            case 0x1005: {
                chip = PL2303_HXN;
                break;
            }
            default: {
                chip = PL2303_HX;
                break;
            }
        }
    }
    port->chip = chip;
}

static void add_setup(struct tendril_serial *port, struct serial_op *op) {
    if (port->chip == PL2303_HXN) {
        // Resets the data pipes.
        hxn_write(op, 0x07, 0x03);
    } else {
        for (size_t i = 0; i < ARRAY_SIZE(init_steps); i++) {
            if (init_steps[i].read) {
                vendor_read(op, init_steps[i].value, init_steps[i].index);
            } else {
                vendor_write(op, init_steps[i].value, init_steps[i].index);
            }
        }
        if (port->chip == PL2303_ORIGINAL) {
            vendor_write(op, 2, 0x24);
        } else {
            vendor_write(op, 2, 0x44);
            vendor_write(op, 8, 0);
            vendor_write(op, 9, 0);
        }
    }
    tendril_serial_pl2303_line(port, op);
    tendril_serial_pl2303_lines(port, op);
}

static void probe_done(
    struct tendril_serial *port,
    struct serial_op *op,
    size_t index,
    int status
) {
    if (index != 0 || status == TENDRIL_ERR_NO_DEVICE) {
        return;
    }
    if (status != TENDRIL_OK) {
        port->chip = PL2303_HXN;
    }
    add_setup(port, op);
}

void tendril_serial_pl2303_setup(struct tendril_serial *port, struct serial_op *op) {
    if (tendril_le16(port->dev->desc.bcd_usb) == 0x0200
     && (port->chip == PL2303_HX || port->chip == PL2303_TA || port->chip == PL2303_TB)) {
        vendor_read(op, 0x8080, port->intf->number);
        op->after = probe_done;
        return;
    }
    add_setup(port, op);
}

static bool rate_listed(uint32_t rate) {
    for (size_t i = 0; i < ARRAY_SIZE(listed_rates); i++) {
        if (listed_rates[i] == rate) {
            return true;
        }
    }
    return false;
}

static uint32_t nearest_quotient(uint64_t divisor) {
    return (uint32_t)((DIVISOR_BASE + divisor / 2) / divisor);
}

// A line's rate is never 0, which tendril_serial_configure() refuses.
static bool encode_rate(int chip, uint32_t rate, uint32_t *out) {
    uint32_t max;

    // The G series takes every rate as it is, and the TA no more than the HX
    // (clean-room specification).
    if (chip == PL2303_HXN) {
        if (rate > 12000000) {
            return false;
        }
        *out = rate;
        return true;
    }
    if (chip == PL2303_TA && rate > 6000000) {
        return false;
    }
    // BEGIN FreeBSD sys/dev/usb/serial/uplcom.c
    switch (chip) {
        case PL2303_ORIGINAL: {
            max = 1228800;
            break;
        }
        case PL2303_HX: {
            max = 6000000;
            break;
        }
        default: {
            max = 12000000;
            break;
        }
    }
    if (rate > max) {
        return false;
    }
    if (rate_listed(rate)) {
        *out = rate;
        return true;
    }
    if (chip == PL2303_ORIGINAL) {
        return false;
    }
    // END FreeBSD sys/dev/usb/serial/uplcom.c

    // rate = 384000000 / (m * 2^e), 11-bit m and 4-bit e, whose low bit goes
    // apart (clean-room specification).
    if (chip == PL2303_TA || chip == PL2303_TB) {
        uint32_t e = 0;
        uint32_t m = nearest_quotient(rate);
        while (m >= 2048) {
            if (e == 15) {
                return false;
            }
            e++;
            m = nearest_quotient((uint64_t)rate << e);
        }
        *out = DIVISOR_FORM | (e & 1) << 16 | (e >> 1) << 13 | m;
        return true;
    }
    // rate = 384000000 / (m * 4^e), 9-bit m and 3-bit e (clean-room
    // specification): m rounded to the nearest, with the smallest e that
    // leaves it under 512. Rates under 46 baud need more.
    uint32_t e = 0;
    uint32_t m = nearest_quotient(rate);
    while (m >= 512) {
        if (e == 7) {
            return false;
        }
        e++;
        m = nearest_quotient((uint64_t)rate << (2 * e));
    }
    *out = DIVISOR_FORM | (e << 1 | m >> 8) << 8 | (m & (uint32_t)0xff);
    return true;
}

void tendril_serial_pl2303_line(struct tendril_serial *port, struct serial_op *op) {
    const struct tendril_serial_config *config = &port->config;
    uint32_t rate;
    uint8_t coding[7];

    if (!encode_rate(port->chip, config->baud, &rate)) {
        op->status = TENDRIL_ERR_INVALID;
        return;
    }

    // CDC PSTN 1.2, 6.3.10, Table 17
    put_le32(coding, rate);
    coding[4] = config->stop_bits;
    coding[5] = config->parity;
    coding[6] = config->data_bits;
    tendril_serial_op_add(
        op, REQ_CLASS_OUT, PSTN_SET_LINE_CODING, 0, port->intf->number, coding,
        (uint16_t)sizeof(coding)
    );

    // RTS/CTS flow control (clean-room specification).
    if (port->chip == PL2303_HXN) {
        uint16_t flow = 0xff;
        if (config->rtscts) {
            flow = 0xfa;
        }
        hxn_write(op, 0x0a, flow);
    } else {
        uint16_t flow = 0;
        if (config->rtscts && port->chip == PL2303_ORIGINAL) {
            flow = 0x41;
        } else if (config->rtscts) {
            flow = 0x61;
        }
        vendor_write(op, 0, flow);
    }
}

// SET_CONTROL_LINE_STATE (CDC PSTN 1.2, 6.3.12).
void tendril_serial_pl2303_lines(struct tendril_serial *port, struct serial_op *op) {
    uint32_t value = 0;

    if (port->dtr) {
        value |= PSTN_LINE_DTR;
    }
    if (port->rts) {
        value |= PSTN_LINE_RTS;
    }
    tendril_serial_op_add(
        op, REQ_CLASS_OUT, PSTN_SET_CONTROL_LINE_STATE, (uint16_t)value, port->intf->number, NULL,
        0
    );
}

// SEND_BREAK, where 0xffff holds the break until one with 0 (CDC PSTN 1.2,
// 6.3.13).
void tendril_serial_pl2303_break(struct tendril_serial *port, struct serial_op *op) {
    uint16_t duration = 0;

    if (port->in_break) {
        duration = 0xffff;
    }
    tendril_serial_op_add(
        op, REQ_CLASS_OUT, PSTN_SEND_BREAK, duration, port->intf->number, NULL, 0
    );
}

// Byte 8 of an interrupt packet holds TENDRIL_SERIAL_* bits (clean-room
// specification).
void tendril_serial_pl2303_status(struct tendril_serial *port, const uint8_t *buf, size_t len) {
    if (len <= 8) {
        return;
    }
    tendril_serial_status_update(port, (uint32_t)buf[8]);
}

#else

// ISO C wants every translation unit to declare something.
struct tendril_serial;

#endif
