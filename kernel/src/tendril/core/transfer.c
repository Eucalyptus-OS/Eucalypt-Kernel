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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/usb_transfer.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2008-2021 Hans Petter Selasky. All rights reserved.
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

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/glue.h>
#include <tendril/spec.h>
#include <tendril/tendril.h>

#include "../core.h"

#define XFER_IDLE 0
#define XFER_PENDING 1
#define XFER_CANCELLING 2
#define XFER_COMPLETING 3
#define XFER_DONE 4
// Waiting in its device's `parked` list.
#define XFER_PARKED 5

static void xfer_done_work(struct tendril_work *work);
static void xfer_timeout_work(struct tendril_work *work);

static void reset_internal(struct tendril_transfer *xfer) {
    struct tendril_transfer_internal *in = &xfer->internal;
    list_init(&in->node);
    tendril_work_init(&in->done, xfer_done_work);
    tendril_timer_init(&in->timeout, xfer_timeout_work);
    in->hcd = NULL;
    in->segments = &in->segment;
    in->num_segments = 0;
    in->bounce = NULL;
    in->bounce_dma = 0;
    in->bounce_size = 0;
    in->mapped = 0;
    in->cancel_status = TENDRIL_OK;
}

void tendril_transfer_init(struct tendril_transfer *xfer, struct tendril_endpoint *ep) {
    memset(xfer, 0, sizeof(struct tendril_transfer));
    xfer->endpoint = ep;
    reset_internal(xfer);
}

static size_t data_length(struct tendril_transfer *xfer) {
    if (xfer->endpoint->type == TENDRIL_ENDPOINT_XFER_CONTROL) {
        return tendril_le16(xfer->setup.length);
    }
    if (xfer->endpoint->type == TENDRIL_ENDPOINT_XFER_ISOC) {
        size_t total = 0;
        for (size_t i = 0; i < xfer->num_iso_packets; i++) {
            total += xfer->iso_packets[i].length;
        }
        return total;
    }
    return xfer->length;
}

static bool is_in(struct tendril_transfer *xfer) {
    if (xfer->endpoint->type == TENDRIL_ENDPOINT_XFER_CONTROL) {
        return (xfer->setup.request_type & TENDRIL_DIR_IN) != 0;
    }
    return (xfer->endpoint->address & TENDRIL_ENDPOINT_DIR_MASK) != 0;
}

static int dma_dir(struct tendril_transfer *xfer) {
    return is_in(xfer) ? TENDRIL_DMA_FROM_DEVICE : TENDRIL_DMA_TO_DEVICE;
}

// Copies what an IN transfer received from its bounce buffer, leaving the rest
// of the caller's buffer alone.
static void copy_back(struct tendril_transfer *xfer) {
    struct tendril_transfer_internal *in = &xfer->internal;

    if (xfer->endpoint->type != TENDRIL_ENDPOINT_XFER_ISOC) {
        memcpy(xfer->buffer, in->bounce, MIN(xfer->actual, in->bounce_size));
        return;
    }
    size_t off = 0;
    for (size_t i = 0; i < xfer->num_iso_packets; i++) {
        struct tendril_iso_packet *pkt = &xfer->iso_packets[i];
        memcpy(
            (char *)xfer->buffer + off, (char *)in->bounce + off, MIN(pkt->actual, pkt->length)
        );
        off += pkt->length;
    }
}

// Undoes map_buffer() or bounce_buffer(), copying bounced IN data back.
static void release_buffer(struct tendril_hc *hc, struct tendril_transfer *xfer, bool copy) {
    struct tendril_transfer_internal *in = &xfer->internal;

    if (in->bounce != NULL) {
        if (copy && is_in(xfer)) {
            copy_back(xfer);
        }
        tendril_dma_free(hc, in->bounce, in->bounce_size);
        in->bounce = NULL;
        in->bounce_size = 0;
    } else if (in->mapped != 0) {
        size_t off = 0;
        for (size_t i = 0; i < in->num_segments; i++) {
            struct tendril_dma_segment *seg = &in->segments[i];
            tendril_glue_dma_unmap(
                hc->ctx, (char *)xfer->buffer + off, seg->len, dma_dir(xfer), seg->addr
            );
            off += seg->len;
        }
    }
    if (in->segments != &in->segment) {
        tendril_free(in->segments, in->segment.len);
    }
    in->segments = &in->segment;
    in->num_segments = 0;
    in->mapped = 0;
}

// Maps the buffer for DMA, one segment per mapping; false asks for a bounce.
static bool map_buffer(struct tendril_hc *hc, struct tendril_transfer *xfer, size_t len) {
    struct tendril_transfer_internal *in = &xfer->internal;
    // With an external array, segment.len holds its size in bytes.
    size_t cap = 1;
    size_t off = 0;

    in->segments = &in->segment;
    in->num_segments = 0;
    while (off < len) {
        uint64_t dma;
        size_t n = tendril_glue_dma_map(
            hc->ctx, (char *)xfer->buffer + off, len - off, dma_dir(xfer), &dma
        );
        if (n == 0) {
            break;
        }
        if (n > len - off) {
            n = len - off;
        }
        bool fits = !hc->data32 || dma + n <= (uint64_t)0x100000000;
        // Controllers take the pages after a transfer's first one whole.
        bool aligned = (off == 0 || (dma & 0xfff) == 0)
                    && (off + n == len || ((dma + n) & 0xfff) == 0);
        if (fits && aligned && in->num_segments == cap) {
            size_t ncap = cap * 4;
            struct tendril_dma_segment *arr = tendril_zalloc(
                ncap * sizeof(struct tendril_dma_segment)
            );
            if (arr == NULL) {
                fits = false;
            } else {
                memcpy(arr, in->segments, in->num_segments * sizeof(struct tendril_dma_segment));
                if (in->segments != &in->segment) {
                    tendril_free(in->segments, cap * sizeof(struct tendril_dma_segment));
                }
                in->segments = arr;
                cap = ncap;
            }
        }
        if (!fits || !aligned) {
            tendril_glue_dma_unmap(hc->ctx, (char *)xfer->buffer + off, n, dma_dir(xfer), dma);
            break;
        }
        in->segments[in->num_segments].addr = dma;
        in->segments[in->num_segments].len = n;
        in->num_segments++;
        off += n;
        in->mapped = off;
    }
    if (in->segments != &in->segment) {
        // Remember the array size for freeing; the first segment lives in the
        // array.
        in->segment.len = cap * sizeof(struct tendril_dma_segment);
    }
    if (off == len) {
        return true;
    }
    release_buffer(hc, xfer, false);
    return false;
}

static int bounce_buffer(struct tendril_hc *hc, struct tendril_transfer *xfer, size_t len) {
    struct tendril_transfer_internal *in = &xfer->internal;
    uint64_t dma;
    void *b = tendril_dma_alloc_limit(hc, len, 64, hc->data32, &dma);
    if (b == NULL) {
        return TENDRIL_ERR_NO_MEMORY;
    }
    if (!is_in(xfer)) {
        memcpy(b, xfer->buffer, len);
    }
    in->bounce = b;
    in->bounce_dma = dma;
    in->bounce_size = len;
    in->segments = &in->segment;
    in->segment.addr = dma;
    in->segment.len = len;
    in->num_segments = 1;
    return TENDRIL_OK;
}

static int prepare_buffer(struct tendril_hc *hc, struct tendril_transfer *xfer) {
    struct tendril_transfer_internal *in = &xfer->internal;
    size_t len = data_length(xfer);

    if (len == 0) {
        return TENDRIL_OK;
    }
    if ((xfer->flags & TENDRIL_XFER_DMA) != 0) {
        if (hc->data32 && xfer->dma + len > (uint64_t)0x100000000) {
            return TENDRIL_ERR_INVALID;
        }
        in->segment.addr = xfer->dma;
        in->segment.len = len;
        in->num_segments = 1;
        return TENDRIL_OK;
    }
    if (map_buffer(hc, xfer, len)) {
        return TENDRIL_OK;
    }
    return bounce_buffer(hc, xfer, len);
}

static int validate(struct tendril_transfer *xfer) {
    struct tendril_endpoint *ep = xfer->endpoint;

    switch (ep->type) {
        case TENDRIL_ENDPOINT_XFER_CONTROL: {
            if (xfer->length < tendril_le16(xfer->setup.length)) {
                return TENDRIL_ERR_INVALID;
            }
            break;
        }
        case TENDRIL_ENDPOINT_XFER_ISOC: {
            if (xfer->num_iso_packets == 0 || xfer->iso_packets == NULL
             || data_length(xfer) > xfer->length) {
                return TENDRIL_ERR_INVALID;
            }
            // A packet is what one service interval carries.
            for (size_t i = 0; i < xfer->num_iso_packets; i++) {
                if (xfer->iso_packets[i].length > ep->max_esit_payload) {
                    return TENDRIL_ERR_INVALID;
                }
            }
            break;
        }
        case TENDRIL_ENDPOINT_XFER_BULK: {
            if (xfer->stream != 0 && xfer->stream > ep->streams) {
                return TENDRIL_ERR_INVALID;
            }
            break;
        }
        default: {
            break;
        }
    }
    if (xfer->stream != 0 && ep->type != TENDRIL_ENDPOINT_XFER_BULK) {
        return TENDRIL_ERR_INVALID;
    }
    if (data_length(xfer) != 0 && xfer->buffer == NULL
     && (xfer->flags & TENDRIL_XFER_DMA) == 0) {
        return TENDRIL_ERR_INVALID;
    }
    return TENDRIL_OK;
}

// Lock held.
static void begin(struct tendril_hc *hc, struct tendril_transfer *xfer) {
    reset_internal(xfer);
    xfer->internal.hc = hc;
    xfer->status = TENDRIL_OK;
    xfer->actual = 0;
    if (xfer->endpoint->type != TENDRIL_ENDPOINT_XFER_ISOC) {
        return;
    }
    for (size_t i = 0; i < xfer->num_iso_packets; i++) {
        xfer->iso_packets[i].actual = 0;
        xfer->iso_packets[i].status = TENDRIL_OK;
    }
}

// Lock held.
static int start(struct tendril_hc *hc, struct tendril_transfer *xfer) {
    struct tendril_endpoint *ep = xfer->endpoint;
    struct tendril_device *dev = ep->dev;
    struct tendril_transfer_internal *in = &xfer->internal;

    if (dev->suspended) {
        return TENDRIL_ERR_SUSPENDED;
    }
    // A clear resets the data toggle under any transfer run meanwhile.
    if (ep->halted || (ep->clearing && ep->streams == 0)) {
        return TENDRIL_ERR_HALTED;
    }
    // No other transfer starts during a change of configuration: submitted, it
    // is refused or parked first, and the change cancels those parked.
    if (ep != &dev->ep0 && !ep->open) {
        return TENDRIL_ERR_INVALID;
    }

    begin(hc, xfer);
    int st = prepare_buffer(hc, xfer);
    if (st != TENDRIL_OK) {
        return st;
    }

    in->state = XFER_PENDING;
    list_add_tail(&ep->transfers, &in->node);
    dev->pending++;

    st = hc->ops->submit(hc, xfer);
    if (st == TENDRIL_ERR_BOUNCE && in->bounce == NULL) {
        release_buffer(hc, xfer, false);
        st = bounce_buffer(hc, xfer, data_length(xfer));
        if (st == TENDRIL_OK) {
            st = hc->ops->submit(hc, xfer);
        }
    }
    if (st != TENDRIL_OK) {
        list_del(&in->node);
        dev->pending--;
        in->state = XFER_IDLE;
        release_buffer(hc, xfer, false);
        return st == TENDRIL_ERR_BOUNCE ? TENDRIL_ERR_NO_MEMORY : st;
    }
    if (xfer->timeout_ms != 0) {
        tendril_timer_arm(hc, &in->timeout, (uint64_t)xfer->timeout_ms * NS_PER_MS);
    }
    if (hc->idle_ms != 0) {
        dev->last_active = tendril_now();
    }
    return TENDRIL_OK;
}

int tendril_transfer_submit(struct tendril_transfer *xfer) {
    struct tendril_endpoint *ep = xfer->endpoint;
    if (ep == NULL) {
        return TENDRIL_ERR_INVALID;
    }
    struct tendril_device *dev = ep->dev;
    struct tendril_hc *hc = dev->hc;
    struct tendril_transfer_internal *in = &xfer->internal;

    int st = validate(xfer);
    if (st != TENDRIL_OK) {
        return st;
    }

    hc_lock(hc);
    if (in->state == XFER_PENDING || in->state == XFER_CANCELLING || in->state == XFER_COMPLETING
     || in->state == XFER_PARKED) {
        hc_unlock(hc);
        return TENDRIL_ERR_BUSY;
    }
    if (dev->gone || hc->dead || hc->removing) {
        hc_unlock(hc);
        return TENDRIL_ERR_NO_DEVICE;
    }
    // What drivers submit during a change of configuration is refused, as
    // start() refuses it, rather than left waiting past their disconnect.
    if (dev->config_busy && !dev->resetting && xfer != dev->config_xfer) {
        hc_unlock(hc);
        return TENDRIL_ERR_BUSY;
    }
    // Nor does it wait on an interface changing setting, whose endpoints the
    // change may free; a change waits for those that wait already.
    if (ep->intf != NULL && ep->intf->changing) {
        hc_unlock(hc);
        return TENDRIL_ERR_BUSY;
    }
    // It goes once the device is back from its reset, awake again where the
    // idle policy suspended it, and its TT buffer cleared.
    if ((dev->resetting && xfer != dev->config_xfer) || dev->idle_suspend || dev->tt_wait) {
        bool wake = dev->idle_suspend;
        begin(hc, xfer);
        in->state = XFER_PARKED;
        list_add_tail(&dev->parked, &in->node);
        hc_unlock(hc);
        if (wake) {
            tendril_device_idle_wake(dev);
        }
        return TENDRIL_OK;
    }
    st = start(hc, xfer);
    hc_unlock(hc);
    return st;
}

// From tendril_hc_poll(), as any other completion; lock held.
static void fail_later(struct tendril_hc *hc, struct tendril_transfer *xfer, int status) {
    xfer->status = status;
    xfer->actual = 0;
    xfer->internal.state = XFER_COMPLETING;
    xfer->endpoint->dev->pending++;
    tendril_queue_work(hc, &xfer->internal.done);
}

void tendril_transfers_unpark(struct tendril_device *dev) {
    struct tendril_hc *hc = dev->hc;

    if (dev->resetting || dev->idle_suspend || dev->tt_wait) {
        return;
    }
    while (!list_empty(&dev->parked)) {
        struct tendril_transfer *xfer = CONTAINER_OF(
            dev->parked.next, struct tendril_transfer, internal.node
        );
        list_del(&xfer->internal.node);
        xfer->internal.state = XFER_IDLE;
        int st = TENDRIL_ERR_NO_DEVICE;
        if (!dev->gone && !hc->dead && !hc->removing) {
            st = start(hc, xfer);
        }
        if (st != TENDRIL_OK) {
            fail_later(hc, xfer, st);
        }
    }
}

void tendril_transfer_complete(
    struct tendril_hc *hc,
    struct tendril_transfer *xfer,
    int status,
    size_t actual
) {
    struct tendril_transfer_internal *in = &xfer->internal;

    if (in->state != XFER_PENDING && in->state != XFER_CANCELLING) {
        return;
    }
    tendril_timer_cancel(hc, &in->timeout);
    list_del(&in->node);
    // A controller that fails with a cancel under way ends the transfer as the
    // cancel asked: the failure is the controller's, not the transfer's.
    if (in->state == XFER_CANCELLING && hc->dead && status != TENDRIL_OK) {
        status = in->cancel_status;
    }
    if (tendril_endpoint_halts(xfer->endpoint, status)) {
        xfer->endpoint->halted = true;
    }
    if (xfer->endpoint->halt_wait != NULL && list_empty(&xfer->endpoint->transfers)) {
        tendril_queue_work(hc, xfer->endpoint->halt_wait);
        xfer->endpoint->halt_wait = NULL;
    }
    // What the controller's driver reports moving is never more than the
    // buffer holds.
    if (xfer->endpoint->type == TENDRIL_ENDPOINT_XFER_ISOC) {
        for (size_t i = 0; i < xfer->num_iso_packets; i++) {
            struct tendril_iso_packet *p = &xfer->iso_packets[i];
            p->actual = MIN(p->actual, p->length);
        }
    }
    xfer->status = status;
    xfer->actual = MIN(actual, data_length(xfer));
    in->state = XFER_COMPLETING;
    tendril_queue_work(hc, &in->done);
}

void tendril_transfer_fail_endpoint(
    struct tendril_hc *hc,
    struct tendril_endpoint *ep,
    int status
) {
    while (!list_empty(&ep->transfers)) {
        struct tendril_transfer *xfer = CONTAINER_OF(
            ep->transfers.next, struct tendril_transfer, internal.node
        );
        tendril_transfer_complete(hc, xfer, status, 0);
    }
}

// BEGIN FreeBSD sys/dev/usb/usb_transfer.c
// Errors after which a split transaction may have left a TT buffer busy: the
// ones FreeBSD's sys/dev/usb/usb_transfer.c (BSD-2-Clause, usbd_transfer_done)
// clears the TT buffer for, all but stalls and cancellations.
static bool tt_error(int status) {
    switch (status) {
        case TENDRIL_ERR_TIMEOUT:
        case TENDRIL_ERR_IO:
        case TENDRIL_ERR_BABBLE:
        case TENDRIL_ERR_OVERRUN:
        case TENDRIL_ERR_PROTOCOL: {
            return true;
        }
        default: {
            return false;
        }
    }
}
// END FreeBSD sys/dev/usb/usb_transfer.c

static void xfer_done_work(struct tendril_work *work) {
    struct tendril_transfer *xfer = CONTAINER_OF(work, struct tendril_transfer, internal.done);
    struct tendril_transfer_internal *in = &xfer->internal;
    struct tendril_hc *hc = in->hc;
    struct tendril_device *dev = xfer->endpoint->dev;

    release_buffer(hc, xfer, true);
    if (xfer->status == TENDRIL_OK && (xfer->flags & TENDRIL_XFER_SHORT_NOT_OK) != 0
     && xfer->endpoint->type != TENDRIL_ENDPOINT_XFER_ISOC && xfer->actual < data_length(xfer)) {
        xfer->status = TENDRIL_ERR_SHORT;
    }
    int type = xfer->endpoint->type;
    bool async = type == TENDRIL_ENDPOINT_XFER_CONTROL
              || type == TENDRIL_ENDPOINT_XFER_BULK;
    if (async && tt_error(xfer->status) && dev->tt_hub != NULL && !dev->gone) {
        hc_lock(hc);
        dev->tt_wait = true;
        hc_unlock(hc);
        if (!tendril_hub_clear_tt(dev, xfer)) {
            hc_lock(hc);
            dev->tt_wait = false;
            tendril_transfers_unpark(dev);
            hc_unlock(hc);
        }
    }

    // The callback may resubmit or free the transfer; keep the device alive.
    hc_lock(hc);
    in->state = XFER_DONE;
    dev->refs++;
    dev->pending--;
    if (hc->idle_ms != 0) {
        dev->last_active = tendril_now();
    }
    bool idle = dev->gone && dev->pending == 0;
    hc_unlock(hc);

    if (xfer->callback != NULL) {
        xfer->callback(xfer);
    }
    if (idle) {
        tendril_device_transfers_idle(dev);
    }
    tendril_device_unref(dev);
}

void tendril_transfer_cancel_locked(
    struct tendril_hc *hc,
    struct tendril_transfer *xfer,
    int status
) {
    struct tendril_transfer_internal *in = &xfer->internal;

    if (in->state == XFER_PARKED) {
        list_del(&in->node);
        fail_later(hc, xfer, status);
        return;
    }
    if (in->state != XFER_PENDING) {
        return;
    }
    in->state = XFER_CANCELLING;
    in->cancel_status = status;
    tendril_timer_cancel(hc, &in->timeout);
    hc->ops->cancel(hc, xfer);
}

bool tendril_transfer_pending(const struct tendril_transfer *xfer) {
    return xfer->internal.state == XFER_PENDING;
}

void tendril_transfer_cancel(struct tendril_transfer *xfer) {
    struct tendril_hc *hc = xfer->internal.hc;
    if (hc == NULL) {
        return;
    }
    hc_lock(hc);
    tendril_transfer_cancel_locked(hc, xfer, TENDRIL_ERR_CANCELLED);
    hc_unlock(hc);
}

static void xfer_timeout_work(struct tendril_work *work) {
    struct tendril_transfer *xfer = CONTAINER_OF(
        work, struct tendril_transfer, internal.timeout.work
    );
    struct tendril_hc *hc = xfer->internal.hc;

    hc_lock(hc);
    tendril_transfer_cancel_locked(hc, xfer, TENDRIL_ERR_TIMEOUT);
    hc_unlock(hc);
}

bool tendril_transfer_done(struct tendril_transfer *xfer) {
    int state = xfer->internal.state;
    return state == XFER_DONE || state == XFER_IDLE;
}

int tendril_transfer_run(struct tendril_transfer *xfer) {
    int st = tendril_transfer_submit(xfer);
    if (st != TENDRIL_OK) {
        return st;
    }
    struct tendril_hc *hc = xfer->internal.hc;
    while (xfer->internal.state != XFER_DONE) {
        tendril_hc_poll(hc);
    }
    return xfer->status;
}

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
) {
    struct tendril_transfer xfer;

    if (length > UINT16_MAX) {
        return TENDRIL_ERR_INVALID;
    }
    tendril_transfer_init(&xfer, &dev->ep0);
    xfer.setup.request_type = request_type;
    xfer.setup.request = request;
    xfer.setup.value = tendril_le16(value);
    xfer.setup.index = tendril_le16(index);
    xfer.setup.length = tendril_le16((uint16_t)length);
    xfer.buffer = data;
    xfer.length = length;
    xfer.timeout_ms = timeout_ms;
    int st = tendril_transfer_run(&xfer);
    if (actual != NULL) {
        *actual = xfer.actual;
    }
    return st;
}
