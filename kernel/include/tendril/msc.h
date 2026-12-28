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

#ifndef TENDRIL_MSC_H
#define TENDRIL_MSC_H 1

#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
#   error "Tendril needs C99 or later."
#endif

#ifdef TENDRIL_NO_MSC
#   error "Tendril's mass storage class driver is disabled by TENDRIL_NO_MSC."
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/tendril.h>

#ifdef __cplusplus
extern "C" {
#endif

// Mass storage: Bulk-Only 1.0, CBI 1.1, and UAS (UASP 1.0) transports,
// carrying SCSI-family commands.

// BEGIN FreeBSD sys/dev/usb/quirk/usb_quirk.h
// Quirks of the TENDRIL_QUIRKS_MSC table: FreeBSD's UQ_MSC_* quirks
// (sys/dev/usb/quirk/usb_quirk.h, BSD-2-Clause), meaning the same as there.
#define TENDRIL_MSC_QUIRK_NO_GETMAXLUN ((uint32_t)1 << 0)
#define TENDRIL_MSC_QUIRK_NO_TEST_UNIT_READY ((uint32_t)1 << 1)
#define TENDRIL_MSC_QUIRK_NO_SYNC_CACHE ((uint32_t)1 << 2)
#define TENDRIL_MSC_QUIRK_NO_INQUIRY ((uint32_t)1 << 3)
#define TENDRIL_MSC_QUIRK_NO_START_STOP ((uint32_t)1 << 4)
#define TENDRIL_MSC_QUIRK_IGNORE_RESIDUE ((uint32_t)1 << 5)
#define TENDRIL_MSC_QUIRK_WRONG_CSW_SIGNATURE ((uint32_t)1 << 6)
#define TENDRIL_MSC_QUIRK_READ_CAP_OFF_BY_ONE ((uint32_t)1 << 7)
#define TENDRIL_MSC_QUIRK_PAD_TO_12 ((uint32_t)1 << 8)
#define TENDRIL_MSC_QUIRK_SHUTTLE_INIT ((uint32_t)1 << 9)
#define TENDRIL_MSC_QUIRK_ALT_IFACE_1 ((uint32_t)1 << 10)
#define TENDRIL_MSC_QUIRK_WIRE_BBB ((uint32_t)1 << 11)
#define TENDRIL_MSC_QUIRK_WIRE_CB ((uint32_t)1 << 12)
#define TENDRIL_MSC_QUIRK_WIRE_CBI ((uint32_t)1 << 13)
#define TENDRIL_MSC_QUIRK_CMD_SCSI ((uint32_t)1 << 14)
#define TENDRIL_MSC_QUIRK_CMD_ATAPI ((uint32_t)1 << 15)
#define TENDRIL_MSC_QUIRK_CMD_UFI ((uint32_t)1 << 16)
#define TENDRIL_MSC_QUIRK_CMD_RBC ((uint32_t)1 << 17)
#define TENDRIL_MSC_QUIRK_IGNORE ((uint32_t)1 << 18)
#define TENDRIL_MSC_QUIRK_NO_RS_CLEAR_UA ((uint32_t)1 << 19)
#define TENDRIL_MSC_QUIRK_SCSI_EJECT ((uint32_t)1 << 20)
// END FreeBSD sys/dev/usb/quirk/usb_quirk.h

struct tendril_msc_lun;

struct tendril_msc_callbacks {
    // A logical unit was probed; check tendril_msc_present() for a medium.
    void (*attach)(struct tendril_msc_lun *lun);
    // The logical unit is gone; its requests have all completed.
    void (*detach)(struct tendril_msc_lun *lun);
    // The medium was inserted, removed or swapped.
    void (*medium_changed)(struct tendril_msc_lun *lun);
};

// Registers the mass storage class driver; call before the first controller is
// added.
void tendril_msc_register(const struct tendril_msc_callbacks *callbacks);

struct tendril_device *tendril_msc_device(struct tendril_msc_lun *lun);
unsigned int tendril_msc_lun_number(struct tendril_msc_lun *lun);
// SCSI peripheral device type: 0x00 direct access, 0x05 CD/DVD, and so on.
int tendril_msc_type(struct tendril_msc_lun *lun);
bool tendril_msc_removable(struct tendril_msc_lun *lun);
bool tendril_msc_present(struct tendril_msc_lun *lun);
bool tendril_msc_write_protected(struct tendril_msc_lun *lun);
uint64_t tendril_msc_blocks(struct tendril_msc_lun *lun);
size_t tendril_msc_block_size(struct tendril_msc_lun *lun);
const char *tendril_msc_vendor(struct tendril_msc_lun *lun);
const char *tendril_msc_product(struct tendril_msc_lun *lun);
const char *tendril_msc_revision(struct tendril_msc_lun *lun);
void tendril_msc_set_user(struct tendril_msc_lun *lun, void *user);
void *tendril_msc_user(struct tendril_msc_lun *lun);

#define TENDRIL_MSC_READ 0
#define TENDRIL_MSC_WRITE 1
#define TENDRIL_MSC_FLUSH 2

struct tendril_msc_request_internal {
    struct tendril_list node;
    struct tendril_msc_lun *lun;
    // Blocks given to commands, or 1 once a flush is, and blocks done.
    size_t issued;
    size_t done_blocks;
    // Commands under way or waiting to go again.
    size_t pending;
    // No more commands are needed: done, or failed.
    bool ended;
    // The block size of the medium the request was submitted for.
    size_t block_size;
};

struct tendril_msc_request {
    int op;
    uint64_t lba;
    size_t count;
    void *buffer;
    void (*done)(struct tendril_msc_request *req);
    void *context;
    int status;
    struct tendril_msc_request_internal internal;
};

// Queues a request; requests complete in order, through `done`, and act as if
// run one after another, though UAS with streams runs several at once.
int tendril_msc_submit(struct tendril_msc_lun *lun, struct tendril_msc_request *req);

// Synchronous helpers, running tendril_hc_poll() until done.
int tendril_msc_read(struct tendril_msc_lun *lun, uint64_t lba, size_t count, void *buf);
int tendril_msc_write(struct tendril_msc_lun *lun, uint64_t lba, size_t count, const void *buf);
int tendril_msc_flush(struct tendril_msc_lun *lun);

// Runs one command, padded as the device's command set wants. `sense`, if not
// NULL, is a 32-byte buffer that receives the sense data of a CHECK CONDITION,
// zero-filled past its end.
int tendril_msc_command(
    struct tendril_msc_lun *lun,
    const uint8_t *cdb,
    size_t cdb_len,
    void *data,
    size_t len,
    bool in,
    uint8_t *sense,
    void (*done)(void *ctx, int status, int scsi_status, size_t actual),
    void *ctx
);

// Probes a removable medium again, reporting changes through medium_changed.
int tendril_msc_check_medium(
    struct tendril_msc_lun *lun,
    void (*done)(void *ctx, int status),
    void *ctx
);

#ifdef __cplusplus
}
#endif

#endif
