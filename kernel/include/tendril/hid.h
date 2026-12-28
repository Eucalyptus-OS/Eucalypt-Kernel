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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/input/ukbd.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 1998 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation by
 * Lennart Augustsson (lennart@augustsson.net) at Carlstedt Research &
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

#ifndef TENDRIL_HID_H
#define TENDRIL_HID_H 1

#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
#   error "Tendril needs C99 or later."
#endif

#ifdef TENDRIL_NO_HID
#   error "Tendril's HID class driver is disabled by TENDRIL_NO_HID."
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/tendril.h>

#ifdef __cplusplus
extern "C" {
#endif

// HID 1.11 class requests and descriptors.
#define TENDRIL_HID_REQ_GET_REPORT 0x01
#define TENDRIL_HID_REQ_GET_IDLE 0x02
#define TENDRIL_HID_REQ_GET_PROTOCOL 0x03
#define TENDRIL_HID_REQ_SET_REPORT 0x09
#define TENDRIL_HID_REQ_SET_IDLE 0x0a
#define TENDRIL_HID_REQ_SET_PROTOCOL 0x0b
#define TENDRIL_DT_HID 0x21
#define TENDRIL_DT_HID_REPORT 0x22

// Report types
#define TENDRIL_HID_INPUT 1
#define TENDRIL_HID_OUTPUT 2
#define TENDRIL_HID_FEATURE 3

// Main item flags
#define TENDRIL_HID_CONSTANT 0x001
#define TENDRIL_HID_VARIABLE 0x002
#define TENDRIL_HID_RELATIVE 0x004
#define TENDRIL_HID_WRAP 0x008
#define TENDRIL_HID_NONLINEAR 0x010
#define TENDRIL_HID_NO_PREFERRED 0x020
#define TENDRIL_HID_NULL_STATE 0x040
#define TENDRIL_HID_VOLATILE 0x080
#define TENDRIL_HID_BUFFERED_BYTES 0x100

// Usages are the usage page in the high 16 bits and the usage ID in the low
// 16.
#define TENDRIL_HID_USAGE(page, id) (((uint32_t)(page) << 16) | (uint32_t)(id))
#define TENDRIL_HID_PAGE_GENERIC_DESKTOP 0x01
#define TENDRIL_HID_PAGE_KEYBOARD 0x07
#define TENDRIL_HID_PAGE_LED 0x08
#define TENDRIL_HID_PAGE_BUTTON 0x09
#define TENDRIL_HID_PAGE_CONSUMER 0x0c
#define TENDRIL_HID_PAGE_DIGITIZER 0x0d

// Keyboard LEDs, as in the boot keyboard output report.
#define TENDRIL_HID_LED_NUM_LOCK 0x01
#define TENDRIL_HID_LED_CAPS_LOCK 0x02
#define TENDRIL_HID_LED_SCROLL_LOCK 0x04
#define TENDRIL_HID_LED_COMPOSE 0x08
#define TENDRIL_HID_LED_KANA 0x10

// Modifiers, as in the boot keyboard input report.
#define TENDRIL_HID_MOD_LCTRL 0x01
#define TENDRIL_HID_MOD_LSHIFT 0x02
#define TENDRIL_HID_MOD_LALT 0x04
#define TENDRIL_HID_MOD_LGUI 0x08
#define TENDRIL_HID_MOD_RCTRL 0x10
#define TENDRIL_HID_MOD_RSHIFT 0x20
#define TENDRIL_HID_MOD_RALT 0x40
#define TENDRIL_HID_MOD_RGUI 0x80

struct tendril_hid_field {
    int type;
    uint8_t report_id;
    uint16_t flags;
    // Position in the report, after any report ID byte.
    size_t bit_offset;
    size_t bit_size;
    size_t count;
    int32_t logical_min;
    int32_t logical_max;
    // The logical extents where the descriptor's physical ones are both 0 or
    // backwards.
    int32_t physical_min;
    int32_t physical_max;
    int32_t unit_exponent;
    uint32_t unit;
    // Usage of the enclosing application collection.
    uint32_t application;
    // The innermost collection enclosing the field, as an index into the
    // descriptor's collections, or SIZE_MAX if there is none.
    size_t collection;
    // The field's usages: usages[0] to usages[num_usages - 1] if num_usages is
    // not 0, else usage_min to usage_max. A variable field's element i has the
    // i-th, the last repeating, and an array field's value v selects the one
    // at index v - logical_min. tendril_hid_field_usage() and
    // tendril_hid_array_usage() look them up.
    uint32_t usage_min;
    uint32_t usage_max;
    uint32_t *usages;
    size_t num_usages;
};

struct tendril_hid_collection {
    // HID 1.11 6.2.2.6: 0 for physical, 1 for application, 2 for logical, and
    // so on.
    uint8_t type;
    uint32_t usage;
    // The enclosing collection, as an index into the descriptor's collections,
    // or SIZE_MAX if there is none.
    size_t parent;
};

struct tendril_hid_report_info {
    int type;
    uint8_t id;
    size_t bits;
};

struct tendril_hid_report_desc {
    struct tendril_hid_field *fields;
    size_t num_fields;
    struct tendril_hid_report_info *reports;
    size_t num_reports;
    // In the order they open in the descriptor.
    struct tendril_hid_collection *collections;
    size_t num_collections;
    // Reports start with a report ID byte.
    bool numbered;
};

int tendril_hid_parse(const uint8_t *desc, size_t size, struct tendril_hid_report_desc **out);
void tendril_hid_free(struct tendril_hid_report_desc *rd);
// Size in bytes of a report, without its report ID byte.
size_t tendril_hid_report_size(const struct tendril_hid_report_desc *rd, int type, uint8_t id);
uint32_t tendril_hid_extract(const uint8_t *data, size_t size, size_t bit_offset, size_t bit_size);
void tendril_hid_insert(
    uint8_t *data,
    size_t size,
    size_t bit_offset,
    size_t bit_size,
    uint32_t value
);
// Element `index` of a field, sign-extended when the logical range is signed.
int32_t tendril_hid_field_get(
    const struct tendril_hid_field *f,
    const uint8_t *data,
    size_t size,
    size_t index
);
void tendril_hid_field_set(
    const struct tendril_hid_field *f,
    uint8_t *data,
    size_t size,
    size_t index,
    int32_t value
);
// The usage of element `index` of a variable field.
uint32_t tendril_hid_field_usage(const struct tendril_hid_field *f, size_t index);
// The usage an array field element value stands for, or 0.
uint32_t tendril_hid_array_usage(const struct tendril_hid_field *f, int32_t value);
// Finds the variable field element with `usage` in reports of `type`.
const struct tendril_hid_field *tendril_hid_find(
    const struct tendril_hid_report_desc *rd,
    int type,
    uint32_t usage,
    size_t *index
);

// Class driver

// BEGIN FreeBSD sys/dev/usb/quirk/usb_quirk.h, sys/dev/usb/input/ukbd.c
// Quirks of the TENDRIL_QUIRKS_HID table: FreeBSD's UQ_HID_IGNORE, the
// interface left to no driver, UQ_KBD_BOOTPROTO, a keyboard driven in its boot
// protocol, and UQ_MS_VENDOR_BTN, a mouse's buttons on its first
// vendor-defined page too (sys/dev/usb/quirk/usb_quirk.h, BSD-2-Clause), and
// an Apple ISO keyboard, whose two keys its sys/dev/usb/input/ukbd.c
// (BSD-2-Clause) swaps back.
#define TENDRIL_HID_QUIRK_IGNORE ((uint32_t)1 << 0)
#define TENDRIL_HID_QUIRK_BOOT_PROTOCOL ((uint32_t)1 << 1)
#define TENDRIL_HID_QUIRK_VENDOR_BUTTONS ((uint32_t)1 << 2)
#define TENDRIL_HID_QUIRK_APPLE_SWAP ((uint32_t)1 << 3)
// END FreeBSD sys/dev/usb/quirk/usb_quirk.h, sys/dev/usb/input/ukbd.c
// No SET_IDLE, which some devices hang on.
#define TENDRIL_HID_QUIRK_NO_SET_IDLE ((uint32_t)1 << 4)

struct tendril_hid;

// What a HID interface looks like, from its application collections.
#define TENDRIL_HID_KEYBOARD 0x01
#define TENDRIL_HID_MOUSE 0x02
#define TENDRIL_HID_ABSOLUTE 0x04
// Joysticks, gamepads, multi-axis controllers, and the controllers of the
// Simulation, VR, Sport, and Game Controls pages, whose controls make no
// pointer events.
#define TENDRIL_HID_GAMEPAD 0x08
#define TENDRIL_HID_CONSUMER 0x10
#define TENDRIL_HID_SYSTEM 0x20
// Pens, touch screens, touch pads, and other digitisers (HID Usage Tables 1.7,
// 16.1).
#define TENDRIL_HID_DIGITISER 0x40

// The most contacts a digitiser event gives, whatever its report descriptor
// has room for.
#define TENDRIL_HID_MAX_CONTACTS 256

// Digitiser contacts: the transducer touches the surface (Tip Switch, or
// Touch), is in range (In Range, or touching where the digitiser has no In
// Range), is meant rather than a palm (Touch Valid, or always where the
// digitiser has no Touch Valid), and its switches.
#define TENDRIL_HID_CONTACT_TIP 0x001
#define TENDRIL_HID_CONTACT_IN_RANGE 0x002
#define TENDRIL_HID_CONTACT_CONFIDENT 0x004
#define TENDRIL_HID_CONTACT_BARREL 0x008
#define TENDRIL_HID_CONTACT_SECONDARY_BARREL 0x010
#define TENDRIL_HID_CONTACT_ERASER 0x020
#define TENDRIL_HID_CONTACT_INVERT 0x040
// The members of a contact the digitiser gives: its position, its pressure,
// and its width and height.
#define TENDRIL_HID_CONTACT_POSITION 0x100
#define TENDRIL_HID_CONTACT_PRESSURE 0x200
#define TENDRIL_HID_CONTACT_SIZE 0x400

// A transducer on a digitiser: a pen, a puck, or a finger.
struct tendril_hid_contact {
    // Contact Identifier, or the contact's place in its event where the
    // digitiser has none.
    uint32_t id;
    // TENDRIL_HID_CONTACT_*
    uint32_t flags;
    // X and Y, in [x_min, x_max] and [y_min, y_max].
    int32_t x;
    int32_t y;
    int32_t x_min;
    int32_t x_max;
    int32_t y_min;
    int32_t y_max;
    // Tip Pressure, in [pressure_min, pressure_max].
    int32_t pressure;
    int32_t pressure_min;
    int32_t pressure_max;
    // Width and Height, as the digitiser gives them.
    int32_t width;
    int32_t height;
};

struct tendril_hid_digitiser_event {
    // The application, such as TENDRIL_HID_USAGE(TENDRIL_HID_PAGE_DIGITIZER,
    // 0x04) for a touch screen.
    uint32_t application;
    // The contacts the digitiser detects, all of them, though they may have
    // come in several reports; one missing from an event is gone. May be NULL
    // where num_contacts is 0.
    const struct tendril_hid_contact *contacts;
    size_t num_contacts;
    // The application's buttons, such as those of a touch pad: bit n is button
    // n + 1.
    uint32_t buttons;
};

struct tendril_hid_pointer_event {
    int32_t dx;
    int32_t dy;
    // Steps of relative wheels: Wheel, and AC Pan.
    int32_t wheel;
    int32_t pan;
    // Bit n is button n + 1, of every button, those the report leaves out as
    // they were.
    uint32_t buttons;
    // The report gave an absolute axis: x and y are valid, in [x_min, x_max]
    // and [y_min, y_max], an axis it left out as it was.
    bool absolute;
    int32_t x;
    int32_t y;
    int32_t x_min;
    int32_t x_max;
    int32_t y_min;
    int32_t y_max;
};

struct tendril_hid_callbacks {
    void (*attach)(struct tendril_hid *hid);
    // The interface is gone; no callbacks follow. The keys, buttons, and
    // controls still held were released just before.
    void (*detach)(struct tendril_hid *hid);
    // Every input report, without its report ID byte, which is passed as `id`.
    // Input reports with an ID the report descriptor does not define are
    // dropped.
    void (*report)(struct tendril_hid *hid, uint8_t id, const uint8_t *data, size_t size);
    // A key, as a keyboard usage page ID, went down or up.
    void (*key)(struct tendril_hid *hid, uint16_t key, bool pressed, uint8_t modifiers);
    void (*pointer)(struct tendril_hid *hid, const struct tendril_hid_pointer_event *ev);
    // A control that works as a button, given as its usage, went down or up:
    // one of the Consumer page, such as a volume or media key, or one of the
    // Generic Desktop page's system controls, such as System Sleep.
    void (*control)(struct tendril_hid *hid, uint32_t usage, bool pressed);
    // A digitiser's contacts and buttons. Without this callback, digitisers
    // but touch pads give pointer events instead, from a contact in range that
    // is not a palm, the same one as long as it stays; with it, a digitiser
    // that has a Device Mode is switched to report its contacts.
    void (*digitiser)(struct tendril_hid *hid, const struct tendril_hid_digitiser_event *ev);
};

// Use the boot protocol on keyboards and mice that support it.
#define TENDRIL_HID_BOOT_PROTOCOL 0x1

// Registers the HID class driver; call before the first controller is added.
void tendril_hid_register(const struct tendril_hid_callbacks *callbacks, uint32_t flags);

struct tendril_interface *tendril_hid_interface(struct tendril_hid *hid);
uint32_t tendril_hid_kinds(struct tendril_hid *hid);
bool tendril_hid_boot_protocol(struct tendril_hid *hid);
const struct tendril_hid_report_desc *tendril_hid_descriptor(struct tendril_hid *hid);
void tendril_hid_set_user(struct tendril_hid *hid, void *user);
void *tendril_hid_user(struct tendril_hid *hid);

// Sets the keyboard LEDs (TENDRIL_HID_LED_*), asynchronously.
int tendril_hid_set_leds(struct tendril_hid *hid, uint8_t leds);

int tendril_hid_get_report(
    struct tendril_hid *hid,
    int type,
    uint8_t id,
    void *buf,
    size_t size,
    void (*done)(void *ctx, int status, size_t actual),
    void *ctx
);
// Output reports go to the interrupt OUT endpoint if there is one.
int tendril_hid_set_report(
    struct tendril_hid *hid,
    int type,
    uint8_t id,
    const void *buf,
    size_t size,
    void (*done)(void *ctx, int status),
    void *ctx
);

#ifdef __cplusplus
}
#endif

#endif
