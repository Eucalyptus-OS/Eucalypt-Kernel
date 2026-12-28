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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/serial/uftdi.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2000 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation by
 * Lennart Augustsson (lennart@augustsson.net).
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

// FTDI serial adapters: chip identification, the vendor control requests, and
// the status bytes heading received data. Follows FTDI AN232B-04 Version 1.1
// and FTDI AN_120 Version 1.2.

#ifndef TENDRIL_NO_SERIAL

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/serial.h>
#include <tendril/spec.h>
#include <tendril/tendril.h>

#include "../core.h"
#include "serial.h"

// BEGIN FreeBSD sys/dev/usb/serial/uftdi.c
#define FTDI_FT232A 0
#define FTDI_FT232B 1
#define FTDI_FT2232D 2
#define FTDI_FT232R 3
#define FTDI_FT2232H 4
#define FTDI_FT4232H 5
#define FTDI_FT232H 6
#define FTDI_FT230X 7
// END FreeBSD sys/dev/usb/serial/uftdi.c

// Vendor requests and their fields (clean-room specification).
#define FTDI_RESET 0x00
#define FTDI_MODEM_CTRL 0x01
#define FTDI_SET_FLOW_CTRL 0x02
#define FTDI_SET_BAUD_RATE 0x03
#define FTDI_SET_DATA 0x04
#define FTDI_SET_LATENCY_TIMER 0x09

#define FTDI_MODEM_DTR ((uint32_t)1 << 0)
#define FTDI_MODEM_RTS ((uint32_t)1 << 1)
#define FTDI_MODEM_SET_DTR ((uint32_t)1 << 8)
#define FTDI_MODEM_SET_RTS ((uint32_t)1 << 9)

#define FTDI_FLOW_RTS_CTS 0x01

#define FTDI_DATA_BREAK ((uint32_t)1 << 14)

#define FTDI_LATENCY_MS 2

// BEGIN FreeBSD sys/dev/usb/serial/uftdi.c
// Chips with several ports, which take the port index in wIndex.
static bool multi_port(int chip) {
    switch (chip) {
        case FTDI_FT2232D:
        case FTDI_FT2232H:
        case FTDI_FT4232H:
        case FTDI_FT232H:
        case FTDI_FT230X: {
            return true;
        }
        default: {
            return false;
        }
    }
}

// Chips with the 12 MHz baud rate reference (FTDI AN_120 Version 1.2, 4.4).
static bool fast_clock(int chip) {
    switch (chip) {
        case FTDI_FT2232H:
        case FTDI_FT4232H:
        case FTDI_FT232H: {
            return true;
        }
        default: {
            return false;
        }
    }
}
// END FreeBSD sys/dev/usb/serial/uftdi.c

// The HP chips and the FT4232HA, by their bcdDevice, as the H chips with as
// many ports, which they work as, and any other chip as an FT232R (FTDI
// DS_FT2233HP Version 1.8, DS_FT4233HP Version 1.4, DS_FT233HP Version 1.6,
// and DS_FT4232HA Version 1.1).
static int later_chip(uint16_t bcd) {
    switch (bcd) {
        // FT2233HP, FT2232HP
        case 0x2800:
        case 0x3000: {
            return FTDI_FT2232H;
        }
        // FT4233HP, FT4232HP, FT4232HA
        case 0x2900:
        case 0x3100:
        case 0x3600: {
            return FTDI_FT4232H;
        }
        // FT233HP, FT232HP
        case 0x3200:
        case 0x3300: {
            return FTDI_FT232H;
        }
        default: {
            return FTDI_FT232R;
        }
    }
}

static uint16_t req_index(const struct tendril_serial *port, uint8_t high) {
    return (uint16_t)((uint32_t)high << 8
                    | (port->port_index & (uint32_t)0xff));
}

static void ftdi_req(struct serial_op *op, uint8_t request, uint16_t value, uint16_t index) {
    tendril_serial_op_add(op, REQ_VENDOR_OUT, request, value, index, NULL, 0);
}

bool tendril_serial_ftdi_init(struct tendril_serial *port) {
    const struct tendril_device_descriptor *desc = &port->dev->desc;
    uint16_t bcd = tendril_le16(desc->bcd_device);
    int chip;

    // BEGIN FreeBSD sys/dev/usb/serial/uftdi.c
    // As FreeBSD's sys/dev/usb/serial/uftdi.c (BSD-2-Clause,
    // uftdi_devtype_setup) does.
    switch (bcd) {
        case 0x0200: {
            if (desc->serial_string == 0) {
                chip = FTDI_FT232B;
            } else {
                chip = FTDI_FT232A;
            }
            break;
        }
        case 0x0400: {
            chip = FTDI_FT232B;
            break;
        }
        case 0x0500: {
            chip = FTDI_FT2232D;
            break;
        }
        case 0x0600: {
            chip = FTDI_FT232R;
            break;
        }
        case 0x0700: {
            chip = FTDI_FT2232H;
            break;
        }
        case 0x0800: {
            chip = FTDI_FT4232H;
            break;
        }
        case 0x0900: {
            chip = FTDI_FT232H;
            break;
        }
        case 0x1000: {
            chip = FTDI_FT230X;
            break;
        }
        default: {
            if (bcd < 0x0200) {
                LOG_WARN("serial: FTDI SIO parts are not supported");
                return false;
            }
            chip = later_chip(bcd);
            break;
        }
    }
    // END FreeBSD sys/dev/usb/serial/uftdi.c

    port->chip = chip;
    if (multi_port(port->chip)) {
        // 1, 2, 3, ... select ports A, B, C, ... (clean-room specification).
        port->port_index = (uint16_t)((uint32_t)1 + port->intf->number);
    } else {
        port->port_index = 0;
    }
    return true;
}

// The largest divisor, in eighths: a whole part of 16383 and 7/8.
#define MAX_DIVISOR ((uint32_t)16383 * 8 + 7)

// Whether the chip has a divisor, in eighths: 1 and 1.5, which SET_BAUD_RATE
// gives as 0 and 1, and a whole part of 2 to 16383 with a fraction, which on
// the FT232A is only 0, 1/8, 1/4, or 1/2 (FTDI AN_120 Version 1.2, 3).
static bool has_divisor(int chip, uint32_t d8) {
    if (d8 == 8 || d8 == 12) {
        return true;
    }
    if (d8 < 16 || d8 > MAX_DIVISOR) {
        return false;
    }
    uint32_t eighths = d8 % 8;
    return chip != FTDI_FT232A || eighths == 0 || eighths == 1 || eighths == 2 || eighths == 4;
}

// How far the rate times a divisor of d8 eighths is from `target`, the
// reference clock in eighths.
static uint64_t miss(uint64_t target, uint32_t d8, uint32_t rate) {
    uint64_t product = (uint64_t)d8 * rate;
    if (product > target) {
        return product - target;
    }
    return target - product;
}

// The SET_BAUD_RATE value of a 3 MHz or 12 MHz reference (FTDI AN_120 Version
// 1.2, 3, 4.3, and 4.4): the divisor that comes nearest the rate, unless it
// misses by more than 3%. A line's rate is never 0, which
// tendril_serial_configure() refuses.
static bool encode_baud(int chip, uint32_t rate, uint32_t *encoded) {
    // Fraction codes by eighths (FTDI AN_120 Version 1.2, 4.3).
    static const uint8_t frac_code[8] = { 0, 3, 2, 4, 1, 5, 6, 7 };

    // BEGIN FreeBSD sys/dev/usb/serial/uftdi.c
    // The 12 MHz reference from 1200 baud on, marked by bit 17, as FreeBSD's
    // sys/dev/usb/serial/uftdi.c (BSD-2-Clause, uftdi_encode_baudrate) picks
    // and marks it.
    bool fast = fast_clock(chip) && rate >= 1200;
    uint32_t clock = fast ? (uint32_t)12000000 : (uint32_t)3000000;
    uint32_t value = fast ? (uint32_t)1 << 17 : 0;
    // END FreeBSD sys/dev/usb/serial/uftdi.c

    // The divisors the chip has on either side of clock / rate, in eighths.
    uint64_t target = (uint64_t)clock * 8;
    uint32_t quotient = (uint32_t)(target / rate);
    uint32_t low = MIN(quotient, MAX_DIVISOR);
    uint32_t high = quotient;
    if (target % rate != 0) {
        high++;
    }
    while (low != 0 && !has_divisor(chip, low)) {
        low--;
    }
    while (high <= MAX_DIVISOR && !has_divisor(chip, high)) {
        high++;
    }

    // The nearer rate, clock * 8 / d8, misses by the smaller miss / d8.
    uint32_t d8 = high;
    if (high > MAX_DIVISOR) {
        d8 = low;
    } else if (low != 0 && miss(target, low, rate) * high < miss(target, high, rate) * low) {
        d8 = low;
    }
    if (d8 == 0 || miss(target, d8, rate) * 100 > (uint64_t)d8 * rate * 3) {
        return false;
    }

    // A divisor of 1 is given as 0, and one of 1.5 as 1 (FTDI AN_120 Version
    // 1.2, 3 and 4.4).
    if (d8 == 12) {
        value |= 1;
    } else if (d8 != 8) {
        value |= d8 / 8 | (uint32_t)frac_code[d8 % 8] << 14;
    }
    *encoded = value;
    return true;
}

// A line's fields are within their ranges, which tendril_serial_configure()
// holds them to.
static uint16_t data_value(const struct tendril_serial *port) {
    const struct tendril_serial_config *config = &port->config;
    uint32_t v = (uint32_t)config->data_bits | (uint32_t)config->parity << 8
               | (uint32_t)config->stop_bits << 11;

    if (port->in_break) {
        v |= FTDI_DATA_BREAK;
    }
    return (uint16_t)v;
}

void tendril_serial_ftdi_setup(struct tendril_serial *port, struct serial_op *op) {
    ftdi_req(op, FTDI_RESET, 0, req_index(port, 0));
    // The chip holds partial packets back until its latency timer, 16 ms by
    // default, runs out (FTDI AN232B-04 Version 1.1, 3.1).
    ftdi_req(op, FTDI_SET_LATENCY_TIMER, FTDI_LATENCY_MS, req_index(port, 0));
    tendril_serial_ftdi_line(port, op);
    tendril_serial_ftdi_lines(port, op);
}

void tendril_serial_ftdi_line(struct tendril_serial *port, struct serial_op *op) {
    uint32_t divisor;

    // The UARTs take 7 or 8 data bits and 1 or 2 stop bits (the features of
    // FTDI's DS_FT232R version 2.16, DS_FT2232D version 2.05, and DS_FT232H
    // version 2.0).
    if (port->config.data_bits < 7 || port->config.stop_bits == TENDRIL_SERIAL_STOP_1_5) {
        op->status = TENDRIL_ERR_UNSUPPORTED;
        return;
    }
    if (!encode_baud(port->chip, port->config.baud, &divisor)) {
        op->status = TENDRIL_ERR_INVALID;
        return;
    }

    // Where the divisor's upper bits go (clean-room specification).
    uint16_t baud_index;
    if (multi_port(port->chip)) {
        baud_index = req_index(port, (uint8_t)(divisor >> 16));
    } else {
        baud_index = (uint16_t)(divisor >> 16);
    }

    uint8_t flow = 0;
    if (port->config.rtscts) {
        flow = FTDI_FLOW_RTS_CTS;
    }

    ftdi_req(op, FTDI_SET_BAUD_RATE, (uint16_t)(divisor & (uint32_t)0xffff), baud_index);
    ftdi_req(op, FTDI_SET_DATA, data_value(port), req_index(port, 0));
    ftdi_req(op, FTDI_SET_FLOW_CTRL, 0, req_index(port, flow));
}

void tendril_serial_ftdi_lines(struct tendril_serial *port, struct serial_op *op) {
    uint32_t value = FTDI_MODEM_SET_DTR | FTDI_MODEM_SET_RTS;

    if (port->dtr) {
        value |= FTDI_MODEM_DTR;
    }
    if (port->rts) {
        value |= FTDI_MODEM_RTS;
    }
    ftdi_req(op, FTDI_MODEM_CTRL, (uint16_t)value, req_index(port, 0));
}

void tendril_serial_ftdi_break(struct tendril_serial *port, struct serial_op *op) {
    ftdi_req(op, FTDI_SET_DATA, data_value(port), req_index(port, 0));
}

// The modem and line status bytes (clean-room specification).
static uint32_t status_bits(uint8_t modem, uint8_t line) {
    uint32_t status = 0;

    if ((modem & 0x10) != 0) {
        status |= TENDRIL_SERIAL_CTS;
    }
    if ((modem & 0x20) != 0) {
        status |= TENDRIL_SERIAL_DSR;
    }
    if ((modem & 0x40) != 0) {
        status |= TENDRIL_SERIAL_RI;
    }
    if ((modem & 0x80) != 0) {
        status |= TENDRIL_SERIAL_DCD;
    }
    if ((line & 0x02) != 0) {
        status |= TENDRIL_SERIAL_OVERRUN;
    }
    if ((line & 0x04) != 0) {
        status |= TENDRIL_SERIAL_PARITY_ERROR;
    }
    if ((line & 0x08) != 0) {
        status |= TENDRIL_SERIAL_FRAMING_ERROR;
    }
    if ((line & 0x10) != 0) {
        status |= TENDRIL_SERIAL_BREAK;
    }
    return status;
}

// Every packet starts with two status bytes (FTDI AN232B-04 Version 1.1, 3.1).
void tendril_serial_ftdi_receive(struct tendril_serial *port, const uint8_t *buf, size_t len) {
    // The core gives no bulk endpoint a packet size of 0.
    size_t chunk = port->in_ep->max_packet;
    size_t off = 0;

    while (off < len && !port->stopped) {
        size_t n = MIN(chunk, len - off);
        if (n < 2) {
            break;
        }
        tendril_serial_status_update(port, status_bits(buf[off], buf[off + 1]));
        if (n > 2 && !port->stopped) {
            tendril_serial_deliver(port, buf + off + 2, n - 2);
        }
        off += n;
    }
}

#else

// ISO C wants every translation unit to declare something.
struct tendril_serial;

#endif
