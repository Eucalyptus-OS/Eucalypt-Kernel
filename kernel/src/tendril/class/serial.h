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

#ifndef TENDRIL_CLASS_SERIAL_H
#define TENDRIL_CLASS_SERIAL_H 1

#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
#   error "Tendril needs C99 or later."
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/serial.h>
#include <tendril/spec.h>
#include <tendril/tendril.h>

#include "../core.h"

// Shared by serial.c and the vendor protocol modules.

#define RX_BUFS 2
#define MAX_REQS 24

#define REQ_CLASS_OUT \
    (TENDRIL_DIR_OUT | TENDRIL_TYPE_CLASS | TENDRIL_RECIP_INTERFACE)
#define REQ_VENDOR_OUT \
    (TENDRIL_DIR_OUT | TENDRIL_TYPE_VENDOR | TENDRIL_RECIP_DEVICE)
#define REQ_VENDOR_IN \
    (TENDRIL_DIR_IN | TENDRIL_TYPE_VENDOR | TENDRIL_RECIP_DEVICE)
#define REQ_VENDOR_IFACE_OUT \
    (TENDRIL_DIR_OUT | TENDRIL_TYPE_VENDOR | TENDRIL_RECIP_INTERFACE)
#define REQ_VENDOR_IFACE_IN \
    (TENDRIL_DIR_IN | TENDRIL_TYPE_VENDOR | TENDRIL_RECIP_INTERFACE)

struct serial_req {
    uint8_t type;
    uint8_t request;
    uint16_t value;
    uint16_t index;
    size_t length;
    uint8_t data[16];
    // How much of the data came back, as a short reply counts as success.
    size_t actual;
    // A stall completes the request, from a function that may not have it.
    bool stall_ok;
};

struct tendril_serial;

// Control requests, run one at a time in the order added.
struct serial_op {
    struct tendril_list node;
    struct serial_req reqs[MAX_REQS];
    size_t count;
    size_t next;
    // Setting up a port carries on past failed requests; later operations stop
    // at the first.
    bool tolerant;
    int status;
    // Called after each request, to read its answer or to add requests.
    void (*after)(struct tendril_serial *port, struct serial_op *op, size_t index, int status);
    void (*done)(void *ctx, int status);
    void *ctx;
    // A change of the line, which sets the whole line: where it fails, the
    // line goes back to the one the device took last, unless another change
    // was asked for since.
    bool sets_line;
    uint32_t line_seq;
    struct tendril_serial_config new_line;
    // The break a CH341's operation sets once it has read the registers, as
    // another may have been asked for since.
    bool break_on;
};

struct serial_write {
    struct tendril_list node;
    const void *data;
    size_t len;
    void (*done)(void *ctx, int status);
    void *ctx;
    // What `done` reports, once the write is finished.
    int status;
};

struct tendril_serial {
    // The interface with the data endpoints, and the one taking requests and
    // reporting status.
    struct tendril_interface *intf;
    struct tendril_interface *ctrl_intf;
    struct tendril_device *dev;
    struct tendril_hc *hc;
    int kind;
    // Owned by the vendor module: the chip model, and the wIndex value naming
    // the port.
    int chip;
    uint16_t port_index;
    uint8_t ch_version;
    // CDC ACM: the Abstract Control Management and Call Management
    // capabilities, and its quirks.
    uint8_t acm_caps;
    uint8_t cm_caps;
    uint32_t quirks;
    struct tendril_endpoint *in_ep;
    struct tendril_endpoint *out_ep;
    struct tendril_endpoint *intr_ep;
    bool stopped;
    bool attached;
    // Requests and writes wait while suspended; nothing is received.
    bool suspended;
    uint32_t status;
    // The line as the operations queued leave it, the changes asked for, and
    // the line the device took last.
    struct tendril_serial_config config;
    uint32_t line_seq;
    struct tendril_serial_config line_taken;
    bool dtr;
    bool rts;
    bool in_break;
    void *user;
    struct tendril_transfer rx[RX_BUFS];
    uint8_t *rx_buf[RX_BUFS];
    size_t rx_size;
    uint32_t rx_idle;
    // Receiving is paused: reads that finish stay idle, in rx_idle.
    bool rx_paused;
    size_t rx_errors;
    struct tendril_transfer intr;
    uint8_t intr_buf[64];
    bool intr_idle;
    size_t intr_errors;
    // CDC ACM: the notification gathered so far, and what remains to skip of
    // one too long to keep.
    uint8_t notify_buf[16];
    size_t notify_len;
    size_t notify_skip;
    struct tendril_timer timer;
    bool poll_queued;
    struct tendril_list ops;
    struct serial_op *op;
    bool in_kick;
    struct tendril_transfer ctrl;
    struct tendril_list writes;
    struct serial_write *writing;
    struct tendril_transfer tx;
    // A write halted the pipe, whose halt is being cleared before the next,
    // and how many clears failed in a row: past MAX_ERRORS, the halt is left
    // and writes fail.
    bool tx_clearing;
    size_t tx_clear_failures;
    // Operations and writes that finished during a call from the embedder,
    // whose `done` waits for tendril_hc_poll() to run done_work, and how many
    // such calls are under way.
    struct tendril_list done_ops;
    struct tendril_list done_writes;
    struct tendril_work done_work;
    size_t in_call;
    // Calls from the core under way, and a disconnect that came during one,
    // which leaves the port to the last to return (see port_hold()).
    size_t holds;
    bool detached;
};

// Appends a request; IN requests read up to 16 bytes into its data. Setting
// op->status instead fails the operation before anything is sent.
void tendril_serial_op_add(
    struct serial_op *op,
    uint8_t type,
    uint8_t request,
    uint16_t value,
    uint16_t index,
    const void *data,
    size_t length
);
// Reports line states and events (TENDRIL_SERIAL_*).
void tendril_serial_status_update(struct tendril_serial *port, uint32_t status);
// Hands received data to the embedder.
void tendril_serial_deliver(struct tendril_serial *port, const uint8_t *data, size_t len);

// FTDI (serial_ftdi.c)

// Works out the chip and port->port_index; false leaves the port unsupported.
bool tendril_serial_ftdi_init(struct tendril_serial *port);
// Brings the port up with port->config, port->dtr, and port->rts.
void tendril_serial_ftdi_setup(struct tendril_serial *port, struct serial_op *op);
// Applies port->config.
void tendril_serial_ftdi_line(struct tendril_serial *port, struct serial_op *op);
// Applies port->dtr and port->rts.
void tendril_serial_ftdi_lines(struct tendril_serial *port, struct serial_op *op);
// Applies port->in_break.
void tendril_serial_ftdi_break(struct tendril_serial *port, struct serial_op *op);
// Data from the bulk IN endpoint.
void tendril_serial_ftdi_receive(struct tendril_serial *port, const uint8_t *buf, size_t len);

// Prolific PL2303 (serial_pl2303.c)

// Makes a first guess at the chip.
void tendril_serial_pl2303_init(struct tendril_serial *port);
void tendril_serial_pl2303_setup(struct tendril_serial *port, struct serial_op *op);
void tendril_serial_pl2303_line(struct tendril_serial *port, struct serial_op *op);
void tendril_serial_pl2303_lines(struct tendril_serial *port, struct serial_op *op);
void tendril_serial_pl2303_break(struct tendril_serial *port, struct serial_op *op);
// Data from the interrupt IN endpoint.
void tendril_serial_pl2303_status(struct tendril_serial *port, const uint8_t *buf, size_t len);

#endif
