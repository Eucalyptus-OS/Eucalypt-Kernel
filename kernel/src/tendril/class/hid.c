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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/input/ukbd.c,
 * sys/dev/hid/hkbd.c, and sys/dev/usb/usb_hid.c (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/quirk/usb_quirk.c
 * (commit dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 1998 The NetBSD Foundation, Inc. All rights reserved.
 * Copyright (c) 1998 Lennart Augustsson. All rights reserved.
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

/* Parts of this file are derived from FreeBSD's sys/dev/usb/usbdevs (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 1998-2004 The NetBSD Foundation, Inc.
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

/* Parts of this file are derived from FreeBSD's sys/dev/hid/hms.c (commit
 * dcc5adb27e3b00f003c2256a9e9aa2fcc20c4d32):
 *
 * Copyright (c) 2020 Vladimir Kondratyev <wulf@FreeBSD.org>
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

#ifndef TENDRIL_NO_HID

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tendril/hid.h>
#include <tendril/spec.h>
#include <tendril/tendril.h>

#include "../core.h"

// HID 1.11 6.2.1: a HID descriptor with one class descriptor entry.
#define HID_DESCRIPTOR_MIN_SIZE 9
#define HID_CTRL_TIMEOUT_MS 5000
#define HID_RETRY_MS 20
// A contact that its digitiser leaves out of its reports this long, while it
// reports others, left with its last report lost.
#define CONTACT_GONE_MS 250
#define HID_MAX_ERRORS 50
// The consumer and system controls held down at once that are kept track of.
#define MAX_CONTROLS 16
#define KEY_ERROR_ROLLOVER 0x01
#define KEY_ERROR_UNDEFINED 0x03
#define KEY_GRAVE_ACCENT 0x35
#define KEY_NON_US_BACKSLASH 0x64
#define KEY_LEFT_CTRL 0xe0
// HID Usage Tables 1.7, table 3.1: the first vendor-defined usage page.
#define PAGE_VENDOR_FIRST 0xff00
#define BUTTON_SECONDARY 2
#define BUTTON_TERTIARY 3
#define GD_USAGE(id) TENDRIL_HID_USAGE(TENDRIL_HID_PAGE_GENERIC_DESKTOP, id)
#define BUTTON_USAGE(id) TENDRIL_HID_USAGE(TENDRIL_HID_PAGE_BUTTON, id)

#define HQ_IGNORE TENDRIL_HID_QUIRK_IGNORE
#define HQ_BOOT_PROTOCOL TENDRIL_HID_QUIRK_BOOT_PROTOCOL
#define HQ_VENDOR_BUTTONS TENDRIL_HID_QUIRK_VENDOR_BUTTONS
#define HQ_APPLE_SWAP TENDRIL_HID_QUIRK_APPLE_SWAP
#define HQ_NO_SET_IDLE TENDRIL_HID_QUIRK_NO_SET_IDLE

// BEGIN FreeBSD sys/dev/usb/quirk/usb_quirk.c, sys/dev/usb/input/ukbd.c, sys/dev/usb/usbdevs
// From FreeBSD's sys/dev/usb/quirk/usb_quirk.c and, for HQ_APPLE_SWAP, the
// ukbd_apple_iso_models[] of its sys/dev/usb/input/ukbd.c (both BSD-2-Clause),
// naming the IDs as its sys/dev/usb/usbdevs (BSD-2-Clause) does.
static const struct tendril_quirk hid_quirks[] = {
    { 0x0b05, 0x1726, 0x0000, 0xffff, HQ_IGNORE }, // ASUS LCM
    { 0x046d, 0xc22d, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // LOGITECH G510S
    { 0x051d, 0x0002, 0x0000, 0xffff, HQ_IGNORE }, // APC UPS
    { 0x051d, 0x0003, 0x0000, 0xffff, HQ_IGNORE }, // APC UPS1000
    { 0x050d, 0x0375, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6H375USB
    { 0x050d, 0x0551, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C550AVR
    { 0x050d, 0x0750, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C1250TWRK
    { 0x050d, 0x0751, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C1500TWRK
    { 0x050d, 0x0900, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C900UNV
    { 0x050d, 0x0910, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C100UNV
    { 0x050d, 0x0912, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C120UNV
    { 0x050d, 0x0980, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C800UNV
    { 0x050d, 0x1100, 0x0000, 0xffff, HQ_IGNORE }, // BELKIN F6C1100UNV
    { 0x0764, 0x0005, 0x0000, 0xffff, HQ_IGNORE }, // CYBERPOWER BC900D
    { 0x0764, 0x0501, 0x0000, 0xffff, HQ_IGNORE }, // CYBERPOWER 1500CAVRLCD
    // CYBERPOWER OR2200LCDRM2U
    { 0x0764, 0x0601, 0x0000, 0xffff, HQ_IGNORE },
    { 0x047c, 0xffff, 0x0000, 0xffff, HQ_IGNORE }, // DELL2 VARIOUS_UPS
    { 0x04b4, 0xfd13, 0x0000, 0xffff, HQ_IGNORE }, // CYPRESS SILVERSHIELD
    { 0x1163, 0x0100, 0x0000, 0xffff, HQ_IGNORE }, // DELORME EARTHMATE
    { 0x1d34, 0x0004, 0x0000, 0xffff, HQ_IGNORE }, // DREAMLINK DL100B
    { 0x04d8, 0x0002, 0x0000, 0xffff, HQ_IGNORE }, // MICROCHIP PICOLCD20X2
    { 0x04d8, 0xc001, 0x0000, 0xffff, HQ_IGNORE }, // MICROCHIP PICOLCD4X20
    { 0x06da, 0xffff, 0x0000, 0xffff, HQ_IGNORE }, // LIEBERT POWERSURE_PXT
    { 0x10af, 0x0004, 0x0000, 0xffff, HQ_IGNORE }, // LIEBERT2 PSI1000
    { 0x10af, 0x0001, 0x0000, 0xffff, HQ_IGNORE }, // LIEBERT2 POWERSURE_PSA
    { 0x0463, 0x0001, 0x0000, 0xffff, HQ_IGNORE }, // MGE UPS1
    { 0x0463, 0xffff, 0x0000, 0xffff, HQ_IGNORE }, // MGE UPS2
    // POWERCOM IMPERIAL_SERIES
    { 0x0d9f, 0x00a2, 0x0000, 0xffff, HQ_IGNORE },
    // POWERCOM SMART_KING_PRO
    { 0x0d9f, 0x00a3, 0x0000, 0xffff, HQ_IGNORE },
    { 0x0d9f, 0x00a4, 0x0000, 0xffff, HQ_IGNORE }, // POWERCOM WOW
    { 0x0d9f, 0x00a5, 0x0000, 0xffff, HQ_IGNORE }, // POWERCOM VANGUARD
    // POWERCOM BLACK_KNIGHT_PRO
    { 0x0d9f, 0x00a6, 0x0000, 0xffff, HQ_IGNORE },
    { 0x09ae, 0x1003, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 AVR550U
    { 0x09ae, 0x1007, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 AVR750U
    { 0x09ae, 0x1008, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 ECO550UPS
    { 0x09ae, 0x1f06, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 T750_INTL
    // TRIPPLITE2 RT_2200_INTL
    { 0x09ae, 0x1f0a, 0x0000, 0xffff, HQ_IGNORE },
    { 0x09ae, 0x2005, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 OMNI1000LCD
    { 0x09ae, 0x2007, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 OMNI900LCD
    // TRIPPLITE2 SMART_2200RMXL2U
    { 0x09ae, 0x3012, 0x0000, 0xffff, HQ_IGNORE },
    { 0x09ae, 0x3014, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 UPS_3014
    // TRIPPLITE2 SU1500RTXL2UA
    { 0x09ae, 0x4001, 0x0000, 0xffff, HQ_IGNORE },
    { 0x09ae, 0x4002, 0x0000, 0xffff, HQ_IGNORE }, // TRIPPLITE2 SU6000RT4U
    // TRIPPLITE2 SU1500RTXL2UA_2
    { 0x09ae, 0x4003, 0x0000, 0xffff, HQ_IGNORE },
    { 0x05ac, 0x1290, 0x0000, 0xffff, HQ_IGNORE }, // APPLE IPHONE
    { 0x05ac, 0x1292, 0x0000, 0xffff, HQ_IGNORE }, // APPLE IPHONE_3G
    { 0x0665, 0x5161, 0x0000, 0xffff, HQ_IGNORE }, // MEGATEC UPS
    { 0x04b4, 0x0bad, 0x0000, 0xffff, HQ_IGNORE }, // CYPRESS WISPY1A
    { 0x1781, 0x083e, 0x0000, 0xffff, HQ_IGNORE }, // METAGEEK WISPY1B
    { 0x1781, 0x083f, 0x0000, 0xffff, HQ_IGNORE }, // METAGEEK WISPY24X
    { 0x1dd5, 0x5000, 0x0000, 0xffff, HQ_IGNORE }, // METAGEEK2 WISPYDBX
    // MICROSOFT NATURAL4000
    { 0x045e, 0x00db, 0x0000, 0xffff, HQ_BOOT_PROTOCOL },
    { 0x1b1c, 0x0a60, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // CORSAIR K60
    { 0x1b1c, 0x1b3f, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // CORSAIR K68
    { 0x1b1c, 0x1b09, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // CORSAIR K70
    { 0x1b1c, 0x1b13, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // CORSAIR K70_RGB
    { 0x1b1c, 0x1b15, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // CORSAIR STRAFE
    { 0x1b1c, 0x1b44, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // CORSAIR STRAFE2
    { 0x04d9, 0xa030, 0x0000, 0xffff, HQ_BOOT_PROTOCOL }, // HOLTEK F85
    // KENSINGTON SLIMBLADE
    { 0x047d, 0x2041, 0x0000, 0xffff, HQ_VENDOR_BUTTONS },
    { 0x05ac, 0x020f, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE FOUNTAIN_ISO
    { 0x05ac, 0x0215, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE GEYSER_ISO
    { 0x05ac, 0x0218, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE GEYSER3_ISO
    { 0x05ac, 0x021b, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE GEYSER4_ISO
    // APPLE GEYSER4_HF_ISO
    { 0x05ac, 0x022a, 0x0000, 0xffff, HQ_APPLE_SWAP },
    { 0x05ac, 0x021e, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE ALU_MINI_ISO
    { 0x05ac, 0x0221, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE ALU_ISO
    { 0x05ac, 0x0250, 0x0000, 0xffff, HQ_APPLE_SWAP }, // APPLE ALU_REVB_ISO
    // APPLE WELLSPRING_ISO
    { 0x05ac, 0x0224, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING2_ISO
    { 0x05ac, 0x0231, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING3_ISO
    { 0x05ac, 0x0237, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING4_ISO
    { 0x05ac, 0x0240, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING4A_ISO
    { 0x05ac, 0x0243, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING5_ISO
    { 0x05ac, 0x0246, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING5A_ISO
    { 0x05ac, 0x0253, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING6_ISO
    { 0x05ac, 0x024d, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING6A_ISO
    { 0x05ac, 0x024a, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING7_ISO
    { 0x05ac, 0x0263, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING7A_ISO
    { 0x05ac, 0x025a, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING8_ISO
    { 0x05ac, 0x0291, 0x0000, 0xffff, HQ_APPLE_SWAP },
    // APPLE WELLSPRING9_ISO
    { 0x05ac, 0x0273, 0x0000, 0xffff, HQ_APPLE_SWAP }
};
// END FreeBSD sys/dev/usb/quirk/usb_quirk.c, sys/dev/usb/input/ukbd.c, sys/dev/usb/usbdevs

// HID 1.11 appendix B: the boot protocol report layouts.
static const uint8_t boot_keyboard_desc[] = {
    0x05, 0x01, 0x09, 0x06, 0xa1, 0x01, 0x75, 0x01, 0x95, 0x08, 0x05, 0x07,
    0x19, 0xe0, 0x29, 0xe7, 0x15, 0x00, 0x25, 0x01, 0x81, 0x02, 0x95, 0x01,
    0x75, 0x08, 0x81, 0x01, 0x95, 0x05, 0x75, 0x01, 0x05, 0x08, 0x19, 0x01,
    0x29, 0x05, 0x91, 0x02, 0x95, 0x01, 0x75, 0x03, 0x91, 0x01, 0x95, 0x06,
    0x75, 0x08, 0x15, 0x00, 0x26, 0xff, 0x00, 0x05, 0x07, 0x19, 0x00, 0x29,
    0xff, 0x81, 0x00, 0xc0
};

static const uint8_t boot_mouse_desc[] = {
    0x05, 0x01, 0x09, 0x02, 0xa1, 0x01, 0x09, 0x01, 0xa1, 0x00, 0x95, 0x03,
    0x75, 0x01, 0x05, 0x09, 0x19, 0x01, 0x29, 0x03, 0x15, 0x00, 0x25, 0x01,
    0x81, 0x02, 0x95, 0x01, 0x75, 0x05, 0x81, 0x01, 0x75, 0x08, 0x95, 0x02,
    0x05, 0x01, 0x09, 0x30, 0x09, 0x31, 0x15, 0x81, 0x25, 0x7f, 0x81, 0x06,
    0xc0, 0xc0
};

#define STEP_SET_BOOT 0
#define STEP_GET_REPORT_DESC 1
#define STEP_SET_REPORT_PROTOCOL 2
#define STEP_SET_IDLE 3
#define STEP_GET_MODE 4
#define STEP_SET_MODE 5
#define STEP_RUNNING 6

// HID Usage Tables 1.7, 16: digitiser usages.
#define DIG_USAGE(id) TENDRIL_HID_USAGE(TENDRIL_HID_PAGE_DIGITIZER, id)
#define DIG_TOUCH_PAD DIG_USAGE(0x05)
#define DIG_DEVICE_CONFIGURATION DIG_USAGE(0x0e)
#define DIG_STYLUS DIG_USAGE(0x20)
#define DIG_PUCK DIG_USAGE(0x21)
#define DIG_FINGER DIG_USAGE(0x22)
#define DIG_TIP_PRESSURE DIG_USAGE(0x30)
#define DIG_IN_RANGE DIG_USAGE(0x32)
#define DIG_TOUCH DIG_USAGE(0x33)
#define DIG_INVERT DIG_USAGE(0x3c)
#define DIG_TIP_SWITCH DIG_USAGE(0x42)
#define DIG_BARREL_SWITCH DIG_USAGE(0x44)
#define DIG_ERASER DIG_USAGE(0x45)
#define DIG_TOUCH_VALID DIG_USAGE(0x47)
#define DIG_WIDTH DIG_USAGE(0x48)
#define DIG_HEIGHT DIG_USAGE(0x49)
#define DIG_CONTACT_IDENTIFIER DIG_USAGE(0x51)
#define DIG_DEVICE_MODE DIG_USAGE(0x52)
#define DIG_DEVICE_IDENTIFIER DIG_USAGE(0x53)
#define DIG_SURFACE_SWITCH DIG_USAGE(0x57)
#define DIG_BUTTON_SWITCH DIG_USAGE(0x58)
#define DIG_CONTACT_COUNT DIG_USAGE(0x54)
#define DIG_SECONDARY_BARREL_SWITCH DIG_USAGE(0x5a)
// HID Usage Tables 1.7, 16.7: Device Mode for a single input, such as a pen,
// and for several, contacts told apart by their Contact Identifiers.
#define MODE_SINGLE_INPUT 1
#define MODE_MULTI_INPUT 2
// Touch pads made for Windows' precision touch pad protocol report their
// contacts through their touch pad application in Device Mode 3, which 16.7
// leaves undefined and Microsoft's Configuration Collection page for them
// gives (Input Mode Feature Report).
#define MODE_TOUCH_PAD 3
// The digitiser applications of an interface whose last event is kept track
// of.
#define MAX_DIGITISERS 4
// A digitiser contact was given In Range, Touch Valid, or Contact Identifier.
#define SEEN_IN_RANGE 0x1
#define SEEN_VALID 0x2
#define SEEN_IDENTIFIER 0x4

struct digitiser {
    // The contacts of the report being read, the transducer collection each is
    // in (SIZE_MAX for those outside any), and the SEEN_* of each: room for as
    // many as a report of the digitiser has.
    struct tendril_hid_contact *contacts;
    size_t *keys;
    uint8_t *seen;
    size_t room;
    // A frame that Contact Count spreads over several reports, with room for
    // as many contacts as Contact Count goes up to, and the contacts still to
    // come.
    struct tendril_hid_contact *frame;
    size_t frame_room;
    size_t num_frame;
    size_t remaining;
    uint32_t frame_buttons;
    // The contacts a digitiser that gives one to a report, with no Contact
    // Count, gave so far, by Contact Identifier, and their applications.
    struct tendril_hid_contact *tracked;
    uint32_t *tracked_apps;
    uint64_t *tracked_times;
    size_t tracked_room;
    size_t num_tracked;
    // The applications whose last event had a contact in range or a button
    // down, and the pointer buttons each holds where it gives pointer events.
    uint32_t held[MAX_DIGITISERS];
    uint32_t held_buttons[MAX_DIGITISERS];
    size_t num_held;
    // The contact whose position pointer events give, by its application and
    // identifier, and when its application last gave it.
    bool following;
    uint32_t follow_application;
    uint32_t follow_id;
    uint64_t follow_time;
};

struct tendril_hid {
    struct tendril_interface *intf;
    struct tendril_device *dev;
    struct tendril_endpoint *in_ep;
    struct tendril_endpoint *out_ep;
    struct tendril_hid_report_desc *rd;
    int subclass;
    int protocol;
    uint32_t quirks;
    bool boot;
    bool stopped;
    bool suspended;
    uint32_t kinds;
    void *user;
    int step;
    struct tendril_async async;
    struct tendril_transfer ctrl;
    uint8_t *desc_buf;
    size_t desc_len;
    struct tendril_transfer in_xfer;
    uint8_t *in_buf;
    size_t in_size;
    size_t errors;
    bool clearing;
    struct tendril_timer retry;
    uint8_t keys[32];
    uint8_t modifiers;
    // The pointer's last state, buttons and absolute axes, and the buttons its
    // mouse applications hold, besides those of digitisers.
    struct tendril_hid_pointer_event pointer;
    uint32_t mouse_buttons;
    // The consumer and system controls held down.
    uint32_t controls[MAX_CONTROLS];
    size_t num_controls;
    // Digitiser interfaces only.
    struct digitiser *dig;
    // The feature report that sets Device Mode being read and written, its ID,
    // and the field the next such report is looked for from.
    uint8_t *mode_buf;
    size_t mode_len;
    uint8_t mode_report;
    size_t mode_at;
    // The output report an LED update is sending.
    size_t led_report;
    bool led_busy;
    bool led_dirty;
    uint8_t leds;
    // Callbacks under way, which may poll the controller, nested, and see the
    // interface disconnected: its state then stays until they return.
    size_t calls;
    // The detach callback ran, and no other follows.
    bool detached;
};

static const struct tendril_hid_callbacks *hid_callbacks;
static uint32_t hid_flags;

static bool bit_get(const uint8_t *map, size_t k) {
    return ((map[k / 8] >> (k % 8)) & 1) != 0;
}

static void bit_set(uint8_t *map, size_t k) {
    map[k / 8] |= (uint8_t)((uint32_t)1 << (k % 8));
}

static void bit_clear(uint8_t *map, size_t k) {
    map[k / 8] &= (uint8_t)~((uint32_t)1 << (k % 8));
}

// Input processing

// BEGIN FreeBSD sys/dev/usb/input/ukbd.c
static size_t apple_swap(const struct tendril_hid *hid, size_t key) {
    if ((hid->quirks & HQ_APPLE_SWAP) == 0) {
        return key;
    }
    if (key == KEY_GRAVE_ACCENT) {
        return KEY_NON_US_BACKSLASH;
    }
    if (key == KEY_NON_US_BACKSLASH) {
        return KEY_GRAVE_ACCENT;
    }
    return key;
}
// END FreeBSD sys/dev/usb/input/ukbd.c

// HID 1.11 6.2.2.5: an element of a Null State field in its null state reports
// a value outside the logical extents, which stands for nothing.
static bool is_null(const struct tendril_hid_field *f, int32_t value) {
    return (f->flags & TENDRIL_HID_NULL_STATE) != 0
        && (value < f->logical_min || value > f->logical_max);
}

// The applications of game controllers, whose sticks and buttons are no
// pointer's: Joystick, Gamepad, and Multi-axis Controller, and those of the
// Simulation, VR, Sport, and Game Controls pages (HID Usage Tables 1.7, 3 and
// 4.1).
static bool game_controller(uint32_t application) {
    uint32_t page = application >> 16;
    return application == GD_USAGE(0x04) || application == GD_USAGE(0x05)
        || application == GD_USAGE(0x08) || (page >= 0x02 && page <= 0x05);
}

// The number, from 1, of the button a usage reports, or 0.
static size_t button_number(const struct tendril_hid *hid, uint32_t usage) {
    size_t n = usage & 0xffff;
    if ((usage >> 16) == TENDRIL_HID_PAGE_BUTTON) {
        return n <= 32 ? n : 0;
    }
    // BEGIN FreeBSD sys/dev/hid/hms.c
    // The buttons FreeBSD's sys/dev/hid/hms.c (BSD-2-Clause) maps these usages
    // to.
    if ((hid->quirks & HQ_VENDOR_BUTTONS) != 0
     && (usage >> 16) == PAGE_VENDOR_FIRST) {
        if (n == 1) {
            return BUTTON_SECONDARY;
        }
        if (n == 2) {
            return BUTTON_TERTIARY;
        }
    }
    // END FreeBSD sys/dev/hid/hms.c
    return 0;
}

static uint32_t array_buttons(const struct tendril_hid *hid, const struct tendril_hid_field *f) {
    // The usages button_number() may take for buttons: those of the Button
    // page, and, with HQ_VENDOR_BUTTONS, some of the first vendor-defined
    // page.
    static const uint32_t spans[][2] = {
        { BUTTON_USAGE(1), BUTTON_USAGE(32) },
        { TENDRIL_HID_USAGE(PAGE_VENDOR_FIRST, 0), TENDRIL_HID_USAGE(PAGE_VENDOR_FIRST, 0xffff) }
    };
    size_t num_spans = (hid->quirks & HQ_VENDOR_BUTTONS) != 0 ? 2 : 1;
    uint32_t mask = 0;
    if (f->num_usages != 0) {
        for (size_t i = 0; i < f->num_usages; i++) {
            size_t n = button_number(hid, f->usages[i]);
            if (n != 0) {
                mask |= (uint32_t)1 << (n - 1);
            }
        }
        return mask;
    }
    for (size_t s = 0; s < num_spans; s++) {
        size_t first = MAX(f->usage_min, spans[s][0]);
        size_t last = MIN(f->usage_max, spans[s][1]);
        for (size_t usage = first; usage <= last; usage++) {
            size_t n = button_number(hid, (uint32_t)usage);
            if (n != 0) {
                mask |= (uint32_t)1 << (n - 1);
            }
        }
    }
    return mask;
}

static void process_keys(struct tendril_hid *hid, uint8_t id, const uint8_t *data, size_t size) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    uint8_t now[32] = { 0 };
    uint8_t covered[32] = { 0 };
    uint8_t variable[32] = { 0 };
    bool any = false;
    bool phantom = false;

    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        // A game controller's keyboard usages are its buttons.
        if (f->type != TENDRIL_HID_INPUT || f->report_id != id
         || (f->flags & TENDRIL_HID_CONSTANT) != 0 || game_controller(f->application)) {
            continue;
        }
        if ((f->flags & TENDRIL_HID_VARIABLE) != 0) {
            for (size_t e = 0; e < f->count; e++) {
                uint32_t usage = tendril_hid_field_usage(f, e);
                if ((usage >> 16) != TENDRIL_HID_PAGE_KEYBOARD
                 || (usage & 0xffff) > 0xff) {
                    continue;
                }
                any = true;
                int32_t v = tendril_hid_field_get(f, data, size, e);
                if (is_null(f, v)) {
                    continue;
                }
                size_t key = apple_swap(hid, usage & 0xff);
                bit_set(covered, key);
                bit_set(variable, key);
                if (v != 0) {
                    bit_set(now, key);
                }
            }
            continue;
        }
        if ((f->usage_min >> 16) != TENDRIL_HID_PAGE_KEYBOARD) {
            continue;
        }
        any = true;
        for (size_t u = f->usage_min & 0xffff; u <= (f->usage_max & 0xffff) && u <= 0xff; u++) {
            bit_set(covered, apple_swap(hid, u));
        }
        for (size_t e = 0; e < f->count; e++) {
            uint32_t usage = tendril_hid_array_usage(f, tendril_hid_field_get(f, data, size, e));
            size_t key = usage & 0xffff;
            if ((usage >> 16) != TENDRIL_HID_PAGE_KEYBOARD || key > 0xff) {
                continue;
            }
            // HID Usage Tables 1.7, 10: ErrorRollOver to ErrorUndefined mean
            // the arrays are unusable.
            if (key >= KEY_ERROR_ROLLOVER && key <= KEY_ERROR_UNDEFINED) {
                phantom = true;
                continue;
            }
            if (key != 0) {
                bit_set(now, apple_swap(hid, key));
            }
        }
    }
    if (!any) {
        return;
    }
    // HID 1.11 Appendix C: the keys of the arrays keep their state through a
    // phantom state, while the modifiers, of variable fields, are still
    // reported.
    for (size_t k = 0; phantom && k < 256; k++) {
        if (bit_get(covered, k) && !bit_get(variable, k)) {
            bit_clear(now, k);
            if (bit_get(hid->keys, k)) {
                bit_set(now, k);
            }
        }
    }

    uint8_t mods = 0;
    for (size_t k = 0; k < 8; k++) {
        bool down = bit_get(covered, KEY_LEFT_CTRL + k)
                  ? bit_get(now, KEY_LEFT_CTRL + k)
                  : ((hid->modifiers >> k) & 1) != 0;
        if (down) {
            mods |= (uint8_t)((uint32_t)1 << k);
        }
    }

    // Releases first, so a quick re-press of a key is never lost.
    for (size_t k = 0; k < 256 && !hid->stopped; k++) {
        if (bit_get(covered, k) && bit_get(hid->keys, k) && !bit_get(now, k)) {
            bit_clear(hid->keys, k);
            if (hid_callbacks->key != NULL) {
                hid_callbacks->key(hid, (uint16_t)k, false, mods);
            }
        }
    }
    for (size_t k = 0; k < 256 && !hid->stopped; k++) {
        if (bit_get(covered, k) && !bit_get(hid->keys, k) && bit_get(now, k)) {
            bit_set(hid->keys, k);
            if (hid_callbacks->key != NULL) {
                hid_callbacks->key(hid, (uint16_t)k, true, mods);
            }
        }
    }
    hid->modifiers = mods;
}

// The pointer's buttons: those of its mouse applications, and those that the
// digitisers giving pointer events hold.
static uint32_t pointer_buttons(struct tendril_hid *hid) {
    uint32_t buttons = hid->mouse_buttons;
    for (size_t h = 0; hid->dig != NULL && h < hid->dig->num_held; h++) {
        buttons |= hid->dig->held_buttons[h];
    }
    return buttons;
}

// a + b, held within int32_t, which the relative elements of one report may
// sum past.
static int32_t add_relative(int32_t a, int32_t b) {
    int64_t sum = (int64_t)a + b;
    if (sum > INT32_MAX) {
        return INT32_MAX;
    }
    if (sum < INT32_MIN) {
        return INT32_MIN;
    }
    return (int32_t)sum;
}

static void process_pointer(
    struct tendril_hid *hid,
    uint8_t id,
    const uint8_t *data,
    size_t size
) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    // The buttons and absolute axes the report leaves out keep their state.
    struct tendril_hid_pointer_event ev = hid->pointer;
    uint32_t covered = 0;
    uint32_t pressed = 0;
    bool have = false;

    ev.dx = 0;
    ev.dy = 0;
    ev.wheel = 0;
    ev.pan = 0;
    ev.absolute = false;
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type != TENDRIL_HID_INPUT || f->report_id != id
         || (f->flags & TENDRIL_HID_CONSTANT) != 0 || game_controller(f->application)) {
            continue;
        }
        // process_digitiser() reads digitisers.
        if ((f->application >> 16) == TENDRIL_HID_PAGE_DIGITIZER) {
            continue;
        }
        if ((f->flags & TENDRIL_HID_VARIABLE) == 0) {
            uint32_t buttons = array_buttons(hid, f);
            if (buttons == 0) {
                continue;
            }
            covered |= buttons;
            have = true;
            for (size_t e = 0; e < f->count; e++) {
                uint32_t usage = tendril_hid_array_usage(
                    f, tendril_hid_field_get(f, data, size, e)
                );
                size_t n = button_number(hid, usage);
                if (n != 0) {
                    pressed |= (uint32_t)1 << (n - 1);
                }
            }
            continue;
        }
        bool relative = (f->flags & TENDRIL_HID_RELATIVE) != 0;
        for (size_t e = 0; e < f->count; e++) {
            uint32_t usage = tendril_hid_field_usage(f, e);
            int32_t v = tendril_hid_field_get(f, data, size, e);
            if (is_null(f, v)) {
                continue;
            }
            switch (usage) {
                case GD_USAGE(0x30): {
                    if (relative) {
                        ev.dx = add_relative(ev.dx, v);
                    } else {
                        ev.absolute = true;
                        ev.x = v;
                        ev.x_min = f->logical_min;
                        ev.x_max = f->logical_max;
                    }
                    have = true;
                    break;
                }
                case GD_USAGE(0x31): {
                    if (relative) {
                        ev.dy = add_relative(ev.dy, v);
                    } else {
                        ev.absolute = true;
                        ev.y = v;
                        ev.y_min = f->logical_min;
                        ev.y_max = f->logical_max;
                    }
                    have = true;
                    break;
                }
                // HID 1.11 6.2.2.5: an absolute wheel gives a position rather
                // than a change, which is all a scroll takes.
                case GD_USAGE(0x38): {
                    if (relative) {
                        ev.wheel = add_relative(ev.wheel, v);
                        have = true;
                    }
                    break;
                }
                case TENDRIL_HID_USAGE(TENDRIL_HID_PAGE_CONSUMER, 0x238): {
                    if (relative) {
                        ev.pan = add_relative(ev.pan, v);
                        have = true;
                    }
                    break;
                }
                default: {
                    size_t n = button_number(hid, usage);
                    if (n != 0) {
                        covered |= (uint32_t)1 << (n - 1);
                        if (v != 0) {
                            pressed |= (uint32_t)1 << (n - 1);
                        }
                        have = true;
                    }
                    break;
                }
            }
        }
    }
    if (!have) {
        return;
    }
    hid->mouse_buttons = (hid->mouse_buttons & ~covered) | (pressed & covered);
    ev.buttons = pointer_buttons(hid);
    hid->pointer = ev;
    if (hid_callbacks->pointer != NULL) {
        hid_callbacks->pointer(hid, &ev);
    }
}

// Consumer and system controls

// Whether a usage is a control that control() reports: any of the Consumer
// page, and the Generic Desktop page's system controls that work as buttons
// (HID Usage Tables 1.7, 4.5, 4.9, 4.10, 4.12, and 4.16).
static bool is_control(uint32_t usage) {
    static const uint16_t system_ids[][2] = {
        { 0x81, 0x8f }, { 0x97, 0xaa }, { 0xb0, 0xb7 }, { 0xc6, 0xca }, { 0xe1, 0xe1 }
    };
    uint32_t page = usage >> 16;
    uint32_t id = usage & 0xffff;
    if (page == TENDRIL_HID_PAGE_CONSUMER) {
        return id != 0;
    }
    if (page != TENDRIL_HID_PAGE_GENERIC_DESKTOP) {
        return false;
    }
    for (size_t i = 0; i < ARRAY_SIZE(system_ids); i++) {
        if (id >= system_ids[i][0] && id <= system_ids[i][1]) {
            return true;
        }
    }
    return false;
}

// Whether a variable field's elements are on-off controls, rather than linear
// ones such as a volume or AC Pan.
static bool on_off(const struct tendril_hid_field *f) {
    return f->logical_min == 0 && f->logical_max == 1;
}

static bool array_has(const struct tendril_hid_field *f, uint32_t usage) {
    if (f->num_usages == 0) {
        return usage >= f->usage_min && usage <= f->usage_max;
    }
    for (size_t i = 0; i < f->num_usages; i++) {
        if (f->usages[i] == usage) {
            return true;
        }
    }
    return false;
}

static bool control_listed(const uint32_t *controls, size_t count, uint32_t usage) {
    for (size_t i = 0; i < count; i++) {
        if (controls[i] == usage) {
            return true;
        }
    }
    return false;
}

// Whether the report says whether a control is down: an array field of it can
// report the control, or a variable element of it is the control, out of its
// null state.
static bool control_covered(
    const struct tendril_hid *hid,
    uint8_t id,
    const uint8_t *data,
    size_t size,
    uint32_t usage
) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type != TENDRIL_HID_INPUT || f->report_id != id
         || (f->flags & TENDRIL_HID_CONSTANT) != 0 || game_controller(f->application)) {
            continue;
        }
        if ((f->flags & TENDRIL_HID_VARIABLE) == 0) {
            if (array_has(f, usage)) {
                return true;
            }
            continue;
        }
        for (size_t e = 0; e < f->count && on_off(f); e++) {
            if (tendril_hid_field_usage(f, e) == usage
             && !is_null(f, tendril_hid_field_get(f, data, size, e))) {
                return true;
            }
        }
    }
    return false;
}

static void process_controls(
    struct tendril_hid *hid,
    uint8_t id,
    const uint8_t *data,
    size_t size
) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    uint32_t now[MAX_CONTROLS];
    size_t num_now = 0;

    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type != TENDRIL_HID_INPUT || f->report_id != id
         || (f->flags & TENDRIL_HID_CONSTANT) != 0 || game_controller(f->application)) {
            continue;
        }
        bool variable = (f->flags & TENDRIL_HID_VARIABLE) != 0;
        if (variable && !on_off(f)) {
            continue;
        }
        for (size_t e = 0; e < f->count && num_now < MAX_CONTROLS; e++) {
            int32_t v = tendril_hid_field_get(f, data, size, e);
            uint32_t usage;
            if (variable) {
                if (v != 1) {
                    continue;
                }
                usage = tendril_hid_field_usage(f, e);
            } else {
                usage = tendril_hid_array_usage(f, v);
            }
            if (is_control(usage) && !control_listed(now, num_now, usage)) {
                now[num_now++] = usage;
            }
        }
    }

    // Releases first, as for keys. A disconnect from a callback releases the
    // rest itself.
    for (size_t i = 0; i < hid->num_controls; ) {
        uint32_t usage = hid->controls[i];
        if (control_listed(now, num_now, usage)
         || !control_covered(hid, id, data, size, usage)) {
            i++;
            continue;
        }
        hid->controls[i] = hid->controls[--hid->num_controls];
        hid_callbacks->control(hid, usage, false);
    }
    for (size_t i = 0; i < num_now && hid->num_controls < MAX_CONTROLS && !hid->stopped; i++) {
        if (!control_listed(hid->controls, hid->num_controls, now[i])) {
            hid->controls[hid->num_controls++] = now[i];
            hid_callbacks->control(hid, now[i], true);
        }
    }
}

// Digitisers

// Whether an application is a digitiser's, of the digitiser page but for
// Device Configuration, which only sets the others up.
static bool is_digitiser(uint32_t application) {
    return (application >> 16) == TENDRIL_HID_PAGE_DIGITIZER
        && application != DIG_DEVICE_CONFIGURATION;
}

// The transducer collection, Stylus, Puck, or Finger, that encloses a
// collection, or SIZE_MAX (HID Usage Tables 1.7, 16.2).
static size_t transducer(const struct tendril_hid_report_desc *rd, size_t collection) {
    for (size_t c = collection; c < rd->num_collections; c = rd->collections[c].parent) {
        uint32_t usage = rd->collections[c].usage;
        if (usage == DIG_STYLUS || usage == DIG_PUCK || usage == DIG_FINGER) {
            return c;
        }
    }
    return SIZE_MAX;
}

static bool contact_usage(uint32_t usage) {
    switch (usage) {
        case GD_USAGE(0x30):
        case GD_USAGE(0x31):
        case DIG_TIP_PRESSURE:
        case DIG_IN_RANGE:
        case DIG_TOUCH:
        case DIG_INVERT:
        case DIG_TIP_SWITCH:
        case DIG_BARREL_SWITCH:
        case DIG_ERASER:
        case DIG_TOUCH_VALID:
        case DIG_WIDTH:
        case DIG_HEIGHT:
        case DIG_CONTACT_IDENTIFIER:
        case DIG_SECONDARY_BARREL_SWITCH: {
            return true;
        }
        default: {
            return false;
        }
    }
}

// The contact of the report being read that the transducer collection `key`
// gives, numbered in the order they come, or SIZE_MAX once there are too many.
static size_t contact_slot(struct digitiser *dig, size_t *count, size_t key) {
    for (size_t i = 0; i < *count; i++) {
        if (dig->keys[i] == key) {
            return i;
        }
    }
    if (*count == dig->room) {
        return SIZE_MAX;
    }
    size_t i = (*count)++;
    memset(&dig->contacts[i], 0, sizeof(struct tendril_hid_contact));
    dig->keys[i] = key;
    dig->seen[i] = 0;
    return i;
}

static void contact_value(
    struct digitiser *dig,
    size_t slot,
    const struct tendril_hid_field *f,
    uint32_t usage,
    int32_t v
) {
    struct tendril_hid_contact *c = &dig->contacts[slot];
    uint32_t flag = 0;
    switch (usage) {
        case GD_USAGE(0x30): {
            c->x = v;
            c->x_min = f->logical_min;
            c->x_max = f->logical_max;
            c->flags |= TENDRIL_HID_CONTACT_POSITION;
            break;
        }
        case GD_USAGE(0x31): {
            c->y = v;
            c->y_min = f->logical_min;
            c->y_max = f->logical_max;
            c->flags |= TENDRIL_HID_CONTACT_POSITION;
            break;
        }
        case DIG_TIP_PRESSURE: {
            c->pressure = v;
            c->pressure_min = f->logical_min;
            c->pressure_max = f->logical_max;
            c->flags |= TENDRIL_HID_CONTACT_PRESSURE;
            break;
        }
        case DIG_WIDTH: {
            c->width = v;
            c->flags |= TENDRIL_HID_CONTACT_SIZE;
            break;
        }
        case DIG_HEIGHT: {
            c->height = v;
            c->flags |= TENDRIL_HID_CONTACT_SIZE;
            break;
        }
        case DIG_CONTACT_IDENTIFIER: {
            c->id = (uint32_t)v;
            dig->seen[slot] |= SEEN_IDENTIFIER;
            break;
        }
        case DIG_IN_RANGE: {
            dig->seen[slot] |= SEEN_IN_RANGE;
            flag = TENDRIL_HID_CONTACT_IN_RANGE;
            break;
        }
        case DIG_TOUCH_VALID: {
            dig->seen[slot] |= SEEN_VALID;
            flag = TENDRIL_HID_CONTACT_CONFIDENT;
            break;
        }
        // HID Usage Tables 1.7, 16.3.1: Touch is to a touch pad what Tip
        // Switch is to a pen.
        case DIG_TIP_SWITCH:
        case DIG_TOUCH: {
            flag = TENDRIL_HID_CONTACT_TIP;
            break;
        }
        case DIG_BARREL_SWITCH: {
            flag = TENDRIL_HID_CONTACT_BARREL;
            break;
        }
        case DIG_SECONDARY_BARREL_SWITCH: {
            flag = TENDRIL_HID_CONTACT_SECONDARY_BARREL;
            break;
        }
        case DIG_ERASER: {
            flag = TENDRIL_HID_CONTACT_ERASER;
            break;
        }
        case DIG_INVERT: {
            flag = TENDRIL_HID_CONTACT_INVERT;
            break;
        }
    }
    if (v != 0) {
        c->flags |= flag;
    }
}

static void contact_defaults(struct tendril_hid_contact *c, uint8_t seen, size_t place) {
    if ((seen & SEEN_IN_RANGE) == 0 && (c->flags & TENDRIL_HID_CONTACT_TIP) != 0) {
        c->flags |= TENDRIL_HID_CONTACT_IN_RANGE;
    }
    if ((seen & SEEN_VALID) == 0) {
        c->flags |= TENDRIL_HID_CONTACT_CONFIDENT;
    }
    if ((seen & SEEN_IDENTIFIER) == 0) {
        c->id = (uint32_t)place;
    }
}

// Without a digitiser callback, a digitiser but a touch pad points: a contact
// in range but for a palm (HID Usage Tables 1.7, 16.5, Touch Valid), the same
// one for as long as it stays, gives the position, and its tip and barrel
// switches buttons 1 to 3, besides the digitiser's own buttons.
static void digitiser_pointer(
    struct tendril_hid *hid,
    uint32_t application,
    const struct tendril_hid_contact *contacts,
    size_t count,
    uint32_t buttons
) {
    struct digitiser *dig = hid->dig;
    uint64_t now = tendril_now();
    // Another application's contact keeps the pointer for as long as it stays.
    bool other = dig->following && dig->follow_application != application
              && now - dig->follow_time < CONTACT_GONE_MS * NS_PER_MS;
    const struct tendril_hid_contact *pick = NULL;
    for (size_t i = 0; i < count && !other; i++) {
        const struct tendril_hid_contact *c = &contacts[i];
        uint32_t need = TENDRIL_HID_CONTACT_IN_RANGE | TENDRIL_HID_CONTACT_CONFIDENT
                      | TENDRIL_HID_CONTACT_POSITION;
        if ((c->flags & need) != need) {
            continue;
        }
        if (dig->following && dig->follow_application == application && c->id == dig->follow_id) {
            pick = c;
            break;
        }
        if (pick == NULL) {
            pick = c;
        }
    }
    if (!other) {
        dig->following = pick != NULL;
    }

    struct tendril_hid_pointer_event ev = hid->pointer;
    ev.dx = 0;
    ev.dy = 0;
    ev.wheel = 0;
    ev.pan = 0;
    ev.absolute = false;
    if (pick != NULL) {
        dig->follow_application = application;
        dig->follow_id = pick->id;
        dig->follow_time = now;
        ev.absolute = true;
        ev.x = pick->x;
        ev.y = pick->y;
        ev.x_min = pick->x_min;
        ev.x_max = pick->x_max;
        ev.y_min = pick->y_min;
        ev.y_max = pick->y_max;
        if ((pick->flags & TENDRIL_HID_CONTACT_TIP) != 0) {
            buttons |= (uint32_t)1 << 0;
        }
        if ((pick->flags & TENDRIL_HID_CONTACT_BARREL) != 0) {
            buttons |= (uint32_t)1 << 1;
        }
        if ((pick->flags & TENDRIL_HID_CONTACT_SECONDARY_BARREL) != 0) {
            buttons |= (uint32_t)1 << 2;
        }
    }
    for (size_t h = 0; h < dig->num_held; h++) {
        if (dig->held[h] == application) {
            dig->held_buttons[h] = buttons;
        }
    }
    ev.buttons = pointer_buttons(hid);
    hid->pointer = ev;
    if (hid_callbacks->pointer != NULL) {
        hid_callbacks->pointer(hid, &ev);
    }
}

static void digitiser_event(
    struct tendril_hid *hid,
    uint32_t application,
    const struct tendril_hid_contact *contacts,
    size_t count,
    uint32_t buttons
) {
    struct digitiser *dig = hid->dig;
    bool held = buttons != 0;
    for (size_t i = 0; i < count; i++) {
        uint32_t down = TENDRIL_HID_CONTACT_TIP | TENDRIL_HID_CONTACT_IN_RANGE;
        held = held || (contacts[i].flags & down) != 0;
    }
    size_t h = 0;
    while (h < dig->num_held && dig->held[h] != application) {
        h++;
    }
    if (held && h == dig->num_held && h < MAX_DIGITISERS) {
        dig->held_buttons[dig->num_held] = 0;
        dig->held[dig->num_held++] = application;
    } else if (!held && h < dig->num_held) {
        dig->num_held--;
        dig->held[h] = dig->held[dig->num_held];
        dig->held_buttons[h] = dig->held_buttons[dig->num_held];
    }

    if (hid_callbacks->digitiser != NULL) {
        struct tendril_hid_digitiser_event ev;
        ev.application = application;
        ev.contacts = contacts;
        ev.num_contacts = count;
        ev.buttons = buttons;
        hid_callbacks->digitiser(hid, &ev);
    } else if (application != DIG_TOUCH_PAD) {
        digitiser_pointer(hid, application, contacts, count, buttons);
    }
}

// The event gives every contact of the application still reported, one that
// left for the last time.
static void track_contact(struct tendril_hid *hid, uint32_t application, uint32_t buttons) {
    struct digitiser *dig = hid->dig;
    struct tendril_hid_contact *c = &dig->contacts[0];
    uint64_t now = tendril_now();
    const uint32_t here = TENDRIL_HID_CONTACT_IN_RANGE | TENDRIL_HID_CONTACT_TIP;
    contact_defaults(c, dig->seen[0], 0);
    size_t i = 0;
    while (i < dig->num_tracked
        && (dig->tracked_apps[i] != application || dig->tracked[i].id != c->id)) {
        i++;
    }
    if (i < dig->tracked_room) {
        dig->tracked[i] = *c;
        dig->tracked_apps[i] = application;
        dig->tracked_times[i] = now;
        dig->num_tracked = MAX(dig->num_tracked, i + 1);
    }
    size_t n = 0;
    for (size_t j = 0; j < dig->num_tracked; j++) {
        if (dig->tracked_apps[j] == application) {
            struct tendril_hid_contact t = dig->tracked[n];
            uint32_t a = dig->tracked_apps[n];
            uint64_t time = dig->tracked_times[n];
            dig->tracked[n] = dig->tracked[j];
            dig->tracked_apps[n] = dig->tracked_apps[j];
            dig->tracked_times[n] = dig->tracked_times[j];
            dig->tracked[j] = t;
            dig->tracked_apps[j] = a;
            dig->tracked_times[j] = time;
            n++;
        }
    }
    // One left out too long is given as gone, this once.
    for (size_t j = 0; j < n; j++) {
        if (now - dig->tracked_times[j] >= CONTACT_GONE_MS * NS_PER_MS) {
            dig->tracked[j].flags &= ~here;
        }
    }
    digitiser_event(hid, application, dig->tracked, n, buttons);
    for (size_t j = 0; j < dig->num_tracked; ) {
        if (dig->tracked_apps[j] == application && (dig->tracked[j].flags & here) == 0) {
            dig->num_tracked--;
            dig->tracked[j] = dig->tracked[dig->num_tracked];
            dig->tracked_apps[j] = dig->tracked_apps[dig->num_tracked];
            dig->tracked_times[j] = dig->tracked_times[dig->num_tracked];
        } else {
            j++;
        }
    }
}

static void process_digitiser(
    struct tendril_hid *hid,
    uint8_t id,
    const uint8_t *data,
    size_t size
) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    struct digitiser *dig = hid->dig;
    uint32_t application = 0;
    for (size_t i = 0; i < rd->num_fields && application == 0; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type == TENDRIL_HID_INPUT && f->report_id == id && is_digitiser(f->application)) {
            application = f->application;
        }
    }
    if (application == 0) {
        return;
    }

    size_t count = 0;
    uint32_t buttons = 0;
    bool counted = false;
    size_t contact_count = 0;
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type != TENDRIL_HID_INPUT || f->report_id != id
         || (f->flags & TENDRIL_HID_CONSTANT) != 0 || f->application != application) {
            continue;
        }
        if ((f->flags & TENDRIL_HID_VARIABLE) == 0) {
            for (size_t e = 0; e < f->count; e++) {
                uint32_t usage = tendril_hid_array_usage(
                    f, tendril_hid_field_get(f, data, size, e)
                );
                size_t n = button_number(hid, usage);
                if (n != 0) {
                    buttons |= (uint32_t)1 << (n - 1);
                }
            }
            continue;
        }
        size_t key = transducer(rd, f->collection);
        for (size_t e = 0; e < f->count; e++) {
            uint32_t usage = tendril_hid_field_usage(f, e);
            int32_t v = tendril_hid_field_get(f, data, size, e);
            if (is_null(f, v)) {
                continue;
            }
            size_t n = button_number(hid, usage);
            if (n != 0) {
                if (v != 0) {
                    buttons |= (uint32_t)1 << (n - 1);
                }
                continue;
            }
            if (usage == DIG_CONTACT_COUNT) {
                counted = true;
                contact_count = v > 0 ? (size_t)v : 0;
                continue;
            }
            if (!contact_usage(usage)) {
                continue;
            }
            size_t slot = contact_slot(dig, &count, key);
            if (slot != SIZE_MAX) {
                contact_value(dig, slot, f, usage, v);
            }
        }
    }

    if (!counted) {
        if (count == 1 && dig->tracked_room != 0 && (dig->seen[0] & SEEN_IDENTIFIER) != 0) {
            track_contact(hid, application, buttons);
            return;
        }
        for (size_t i = 0; i < count; i++) {
            contact_defaults(&dig->contacts[i], dig->seen[i], i);
        }
        digitiser_event(hid, application, dig->contacts, count, buttons);
        return;
    }
    // A Contact Count other than 0 starts a frame of that many contacts, which
    // the reports after it, with a count of 0, go on with where it holds more
    // contacts than a report does, as in the hybrid mode of Microsoft's
    // Selecting Packet Reporting Modes in Multi-touch Drivers; a count of 0
    // with no frame going on is a frame without contacts.
    if (contact_count != 0) {
        dig->num_frame = 0;
        dig->remaining = contact_count;
        dig->frame_buttons = 0;
    }
    size_t valid = MIN(count, dig->remaining);
    dig->remaining -= valid;
    dig->frame_buttons |= buttons;
    for (size_t i = 0; i < valid && dig->num_frame < dig->frame_room; i++) {
        size_t place = dig->num_frame++;
        dig->frame[place] = dig->contacts[i];
        contact_defaults(&dig->frame[place], dig->seen[i], place);
    }
    if (dig->remaining == 0) {
        digitiser_event(hid, application, dig->frame, dig->num_frame, dig->frame_buttons);
        dig->num_frame = 0;
        dig->frame_buttons = 0;
    }
}

static void release_all(struct tendril_hid *hid) {
    for (size_t k = 0; k < 256; k++) {
        if (bit_get(hid->keys, k)) {
            bit_clear(hid->keys, k);
            if (hid_callbacks->key != NULL) {
                hid_callbacks->key(hid, (uint16_t)k, false, 0);
            }
        }
    }
    hid->modifiers = 0;
    while (hid->dig != NULL && hid->dig->num_held != 0) {
        digitiser_event(hid, hid->dig->held[hid->dig->num_held - 1], NULL, 0, 0);
    }
    while (hid->num_controls != 0) {
        // Only a control callback has controls held.
        hid_callbacks->control(hid, hid->controls[--hid->num_controls], false);
    }
    hid->mouse_buttons = 0;
    if (hid->pointer.buttons != 0) {
        struct tendril_hid_pointer_event ev;
        memset(&ev, 0, sizeof(struct tendril_hid_pointer_event));
        hid->pointer.buttons = 0;
        if (hid_callbacks->pointer != NULL) {
            hid_callbacks->pointer(hid, &ev);
        }
    }
}

static bool has_input_report(const struct tendril_hid_report_desc *rd, uint8_t id) {
    for (size_t i = 0; i < rd->num_reports; i++) {
        if (rd->reports[i].type == TENDRIL_HID_INPUT && rd->reports[i].id == id) {
            return true;
        }
    }
    return false;
}

static void in_submit(struct tendril_hid *hid);
static bool call_done(struct tendril_hid *hid);

static void clear_done(void *ctx, int status) {
    struct tendril_hid *hid = ctx;

    (void)status;
    hid->clearing = false;
}

static void clear_halt(struct tendril_hid *hid) {
    if (hid->clearing) {
        return;
    }
    hid->clearing = true;
    if (tendril_endpoint_clear_halt(hid->in_ep, clear_done, hid) != TENDRIL_OK) {
        hid->clearing = false;
    }
}

static void in_failed(struct tendril_hid *hid, int status) {
    struct tendril_hc *hc = hid->dev->hc;
    // Refused while the halt is being cleared: tried again after the clear.
    bool waiting = status == TENDRIL_ERR_HALTED && hid->clearing;
    if (!waiting && ++hid->errors > HID_MAX_ERRORS) {
        LOG_WARN("HID: input keeps failing (%s), giving up", tendril_status_str(status));
        return;
    }
    hc_lock(hc);
    tendril_timer_arm(hc, &hid->retry, HID_RETRY_MS * NS_PER_MS);
    hc_unlock(hc);
}

// Hands an input report to the callbacks, until one of them sees the interface
// disconnected.
static void deliver(struct tendril_hid *hid, uint8_t id, const uint8_t *data, size_t size) {
    if (hid_callbacks->report != NULL) {
        hid_callbacks->report(hid, id, data, size);
    }
    if (!hid->stopped && (hid->kinds & TENDRIL_HID_KEYBOARD) != 0) {
        process_keys(hid, id, data, size);
    }
    if (!hid->stopped && (hid->kinds & (TENDRIL_HID_MOUSE | TENDRIL_HID_ABSOLUTE)) != 0) {
        process_pointer(hid, id, data, size);
    }
    if (!hid->stopped && hid_callbacks->control != NULL) {
        process_controls(hid, id, data, size);
    }
    if (!hid->stopped && hid->dig != NULL) {
        process_digitiser(hid, id, data, size);
    }
}

static void in_done(struct tendril_transfer *xfer) {
    struct tendril_hid *hid = xfer->context;

    switch (xfer->status) {
        case TENDRIL_OK: {
            hid->errors = 0;
            const uint8_t *data = hid->in_buf;
            size_t size = xfer->actual;
            uint8_t id = 0;
            // The boot protocol's report descriptors are not numbered.
            if (hid->rd->numbered) {
                // Reports with the reserved ID 0 (HID 1.11 6.2.2.7), or an ID
                // that no input report of the descriptor has, are dropped
                // (clean-room specification).
                if (size == 0 || data[0] == 0 || !has_input_report(hid->rd, data[0])) {
                    break;
                }
                id = data[0];
                data++;
                size--;
            }
            hid->calls++;
            deliver(hid, id, data, size);
            if (!call_done(hid)) {
                return;
            }
            break;
        }
        case TENDRIL_ERR_NO_DEVICE:
        case TENDRIL_ERR_CANCELLED:
        case TENDRIL_ERR_SUSPENDED: {
            return;
        }
        default: {
            if (tendril_endpoint_halts(hid->in_ep, xfer->status)) {
                clear_halt(hid);
            }
            in_failed(hid, xfer->status);
            return;
        }
    }
    if (!hid->suspended) {
        in_submit(hid);
    }
}

static void retry_work(struct tendril_work *work) {
    struct tendril_hid *hid = CONTAINER_OF(work, struct tendril_hid, retry.work);
    if (!hid->suspended) {
        in_submit(hid);
    }
}

static void in_submit(struct tendril_hid *hid) {
    struct tendril_transfer *xfer = &hid->in_xfer;
    tendril_transfer_init(xfer, hid->in_ep);
    xfer->buffer = hid->in_buf;
    xfer->length = hid->in_size;
    xfer->callback = in_done;
    xfer->context = hid;
    int st = tendril_transfer_submit(xfer);
    // A refusal, such as for want of memory, may pass as a failed transfer
    // may; a device gone or suspended is polled no more. A halt whose clear
    // failed is cleared again.
    if (st == TENDRIL_ERR_HALTED) {
        clear_halt(hid);
    }
    if (st != TENDRIL_OK && st != TENDRIL_ERR_NO_DEVICE && st != TENDRIL_ERR_SUSPENDED) {
        in_failed(hid, st);
    }
}

// Setup

static uint32_t classify(const struct tendril_hid_report_desc *rd) {
    uint32_t kinds = 0;
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type != TENDRIL_HID_INPUT) {
            continue;
        }
        if (game_controller(f->application)) {
            kinds |= TENDRIL_HID_GAMEPAD;
            continue;
        }
        switch (f->application) {
            case GD_USAGE(0x06):
            case GD_USAGE(0x07): {
                kinds |= TENDRIL_HID_KEYBOARD;
                break;
            }
            case GD_USAGE(0x01):
            case GD_USAGE(0x02): {
                for (size_t e = 0; e < f->count && (f->flags & TENDRIL_HID_VARIABLE) != 0; e++) {
                    if (tendril_hid_field_usage(f, e) == GD_USAGE(0x30)) {
                        kinds |= (f->flags & TENDRIL_HID_RELATIVE) != 0
                               ? TENDRIL_HID_MOUSE
                               : TENDRIL_HID_ABSOLUTE;
                    }
                }
                break;
            }
            case TENDRIL_HID_USAGE(TENDRIL_HID_PAGE_CONSUMER, 0x01): {
                kinds |= TENDRIL_HID_CONSUMER;
                break;
            }
            case GD_USAGE(0x80): {
                kinds |= TENDRIL_HID_SYSTEM;
                break;
            }
            default: {
                if (!is_digitiser(f->application)) {
                    break;
                }
                kinds |= TENDRIL_HID_DIGITISER;
                // Its contacts point, but for those of a touch pad, which
                // points through its mouse application.
                if (f->application != DIG_TOUCH_PAD) {
                    kinds |= TENDRIL_HID_ABSOLUTE;
                }
                break;
            }
        }
    }
    return kinds;
}

static size_t largest_input(const struct tendril_hid_report_desc *rd) {
    size_t max = 0;
    for (size_t i = 0; i < rd->num_reports; i++) {
        if (rd->reports[i].type == TENDRIL_HID_INPUT) {
            size_t n = (rd->reports[i].bits + 7) / 8 + (rd->numbered ? 1 : 0);
            max = MAX(max, n);
        }
    }
    return max;
}

static bool contact_field(const struct tendril_hid_field *f) {
    if (f->type != TENDRIL_HID_INPUT || (f->flags & TENDRIL_HID_CONSTANT) != 0
     || (f->flags & TENDRIL_HID_VARIABLE) == 0 || !is_digitiser(f->application)) {
        return false;
    }
    for (size_t e = 0; e < f->count; e++) {
        if (contact_usage(tendril_hid_field_usage(f, e))) {
            return true;
        }
    }
    return false;
}

static void digitiser_free(struct digitiser *dig) {
    if (dig == NULL) {
        return;
    }
    tendril_free(dig->contacts, dig->room * sizeof(struct tendril_hid_contact));
    tendril_free(dig->keys, dig->room * sizeof(size_t));
    tendril_free(dig->seen, dig->room);
    tendril_free(dig->frame, dig->frame_room * sizeof(struct tendril_hid_contact));
    tendril_free(dig->tracked, dig->tracked_room * sizeof(struct tendril_hid_contact));
    tendril_free(dig->tracked_apps, dig->tracked_room * sizeof(uint32_t));
    tendril_free(dig->tracked_times, dig->tracked_room * sizeof(uint64_t));
    tendril_free(dig, sizeof(struct digitiser));
}

// Room for every contact the report descriptor describes, up to
// TENDRIL_HID_MAX_CONTACTS: in a report, as many as it has transducer
// collections, and in a frame, as many as Contact Count goes up to.
static struct digitiser *digitiser_alloc(const struct tendril_hid_report_desc *rd) {
    // The transducer of each field that gives contacts, or not_contact, and
    // the transducers of each report, counted where each is first met.
    const size_t not_contact = SIZE_MAX - 1;
    size_t num = MAX(rd->num_fields, (size_t)1);
    size_t *keys = tendril_zalloc(num * sizeof(size_t));
    size_t *per_report = tendril_zalloc(256 * sizeof(size_t));
    bool *counted = tendril_zalloc(256 * sizeof(bool));
    size_t room = 1;
    size_t frame_room = 1;
    size_t tracked_room = 0;
    if (keys == NULL || per_report == NULL || counted == NULL) {
        tendril_free(keys, num * sizeof(size_t));
        tendril_free(per_report, 256 * sizeof(size_t));
        tendril_free(counted, 256 * sizeof(bool));
        return NULL;
    }
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        keys[i] = contact_field(f) ? transducer(rd, f->collection) : not_contact;
        if (keys[i] != not_contact) {
            bool met = false;
            for (size_t j = 0; j < i && !met; j++) {
                met = keys[j] == keys[i] && rd->fields[j].report_id == f->report_id;
            }
            if (!met) {
                per_report[f->report_id]++;
                room = MAX(room, per_report[f->report_id]);
            }
        }
        if (f->type != TENDRIL_HID_INPUT || !is_digitiser(f->application)
         || (f->flags & TENDRIL_HID_VARIABLE) == 0 || f->logical_max <= 0) {
            continue;
        }
        for (size_t e = 0; e < f->count; e++) {
            if (tendril_hid_field_usage(f, e) == DIG_CONTACT_COUNT) {
                frame_room = MAX(frame_room, (size_t)f->logical_max);
                counted[f->report_id] = true;
            }
        }
    }
    // A report of one contact, with no Contact Count, keeps those it gives, as
    // many as Contact Identifier goes up to.
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (keys[i] == not_contact || per_report[f->report_id] != 1 || counted[f->report_id]
         || f->logical_max < 0) {
            continue;
        }
        for (size_t e = 0; e < f->count; e++) {
            if (tendril_hid_field_usage(f, e) == DIG_CONTACT_IDENTIFIER) {
                tracked_room = MAX(tracked_room, (size_t)f->logical_max + 1);
            }
        }
    }
    tendril_free(keys, num * sizeof(size_t));
    tendril_free(per_report, 256 * sizeof(size_t));
    tendril_free(counted, 256 * sizeof(bool));
    room = MIN(room, (size_t)TENDRIL_HID_MAX_CONTACTS);
    frame_room = MIN(MAX(frame_room, room), (size_t)TENDRIL_HID_MAX_CONTACTS);
    tracked_room = MIN(tracked_room, (size_t)TENDRIL_HID_MAX_CONTACTS);

    struct digitiser *dig = tendril_zalloc(sizeof(struct digitiser));
    if (dig == NULL) {
        return NULL;
    }
    dig->room = room;
    dig->frame_room = frame_room;
    dig->tracked_room = tracked_room;
    dig->contacts = tendril_zalloc(room * sizeof(struct tendril_hid_contact));
    dig->keys = tendril_zalloc(room * sizeof(size_t));
    dig->seen = tendril_zalloc(room);
    dig->frame = tendril_zalloc(frame_room * sizeof(struct tendril_hid_contact));
    if (tracked_room != 0) {
        dig->tracked = tendril_zalloc(tracked_room * sizeof(struct tendril_hid_contact));
        dig->tracked_apps = tendril_zalloc(tracked_room * sizeof(uint32_t));
        dig->tracked_times = tendril_zalloc(tracked_room * sizeof(uint64_t));
    }
    bool tracking = tracked_room == 0
                 || (dig->tracked != NULL && dig->tracked_apps != NULL
                  && dig->tracked_times != NULL);
    if (dig->contacts == NULL || dig->keys == NULL || dig->seen == NULL || dig->frame == NULL
     || !tracking) {
        digitiser_free(dig);
        return NULL;
    }
    return dig;
}

static void hid_destroy(struct tendril_hid *hid) {
    tendril_hid_free(hid->rd);
    tendril_free(hid->desc_buf, hid->desc_len);
    tendril_free(hid->in_buf, hid->in_size);
    tendril_free(hid->mode_buf, hid->mode_len);
    digitiser_free(hid->dig);
    tendril_free(hid, sizeof(struct tendril_hid));
}

// Ends a callback that hid->calls counts: false where the interface was
// disconnected meanwhile, its state freed once no callback is under way.
static bool call_done(struct tendril_hid *hid) {
    hid->calls--;
    if (!hid->detached) {
        return true;
    }
    if (hid->calls == 0) {
        hid_destroy(hid);
    }
    return false;
}

static void hid_ready(struct tendril_hid *hid) {
    hid->kinds = classify(hid->rd);
    size_t report = largest_input(hid->rd);
    size_t mps = hid->in_ep->max_packet;
    // A full-size report ends the transfer only if the transfer is exactly
    // that long.
    hid->in_size = report >= mps ? report : mps;
    hid->in_buf = tendril_zalloc(hid->in_size);
    if (hid->in_buf == NULL) {
        hid->stopped = true;
        return;
    }
    if ((hid->kinds & TENDRIL_HID_DIGITISER) != 0) {
        hid->dig = digitiser_alloc(hid->rd);
        if (hid->dig == NULL) {
            hid->stopped = true;
            return;
        }
    }
    hid->step = STEP_RUNNING;
    LOG_INFO(
        "HID: interface %u ready:%s%s%s%s%s%s%s%s",
        hid->intf->number,
        (hid->kinds & TENDRIL_HID_KEYBOARD) != 0 ? " keyboard" : "",
        (hid->kinds & TENDRIL_HID_MOUSE) != 0 ? " mouse" : "",
        (hid->kinds & TENDRIL_HID_ABSOLUTE) != 0 ? " absolute pointer" : "",
        (hid->kinds & TENDRIL_HID_GAMEPAD) != 0 ? " gamepad" : "",
        (hid->kinds & TENDRIL_HID_CONSUMER) != 0 ? " consumer" : "",
        (hid->kinds & TENDRIL_HID_SYSTEM) != 0 ? " system" : "",
        (hid->kinds & TENDRIL_HID_DIGITISER) != 0 ? " digitiser" : "",
        hid->boot ? " (boot protocol)" : ""
    );
    if (hid_callbacks->attach != NULL) {
        hid->calls++;
        hid_callbacks->attach(hid);
        if (!call_done(hid)) {
            return;
        }
    }
    in_submit(hid);
}

static void hid_fail(struct tendril_hid *hid, int st, const char *what) {
    LOG_WARN("HID: %s failed: %s", what, tendril_status_str(st));
    hid->stopped = true;
}

static void ctrl(
    struct tendril_hid *hid,
    int step,
    uint8_t request_type,
    uint8_t request,
    uint16_t value,
    void *data,
    size_t length
) {
    hid->step = step;
    int st = tendril_control_async(
        hid->dev, &hid->ctrl, request_type, request, value, hid->intf->number, data, length,
        &hid->async
    );
    if (st != TENDRIL_OK) {
        hid->async.status = st;
        hid->async.work.fn(&hid->async.work);
    }
}

static void set_idle(struct tendril_hid *hid) {
    if ((hid->quirks & HQ_NO_SET_IDLE) != 0) {
        hid->step = STEP_SET_IDLE;
        hid->async.status = TENDRIL_OK;
        hid->async.work.fn(&hid->async.work);
        return;
    }
    // HID 1.11 7.2.4: duration 0, report only on change.
    ctrl(
        hid, STEP_SET_IDLE, TENDRIL_DIR_OUT | TENDRIL_TYPE_CLASS | TENDRIL_RECIP_INTERFACE,
        TENDRIL_HID_REQ_SET_IDLE, 0, NULL,
        0
    );
}

// The Device Mode a digitiser callback asks for: multi-input where contacts
// have Contact Identifiers, as HID Usage Tables 1.7, 16.7 has them for that
// mode, the touch pad mode for a touch pad that has it, and single input
// otherwise; or -1 where the field cannot take it.
static int32_t digitiser_mode(
    const struct tendril_hid_report_desc *rd,
    const struct tendril_hid_field *f
) {
    bool touch_pad = false;
    for (size_t i = 0; i < rd->num_fields; i++) {
        if (rd->fields[i].type == TENDRIL_HID_INPUT
         && rd->fields[i].application == DIG_TOUCH_PAD) {
            touch_pad = true;
        }
    }
    int32_t mode = MODE_SINGLE_INPUT;
    if (tendril_hid_find(rd, TENDRIL_HID_INPUT, DIG_CONTACT_IDENTIFIER, NULL) != NULL) {
        mode = MODE_MULTI_INPUT;
        if (touch_pad && f->logical_max >= MODE_TOUCH_PAD) {
            mode = MODE_TOUCH_PAD;
        }
    }
    if (mode < f->logical_min || mode > f->logical_max) {
        return -1;
    }
    return mode;
}

// Whether the feature field holds a Device Mode the digitiser callback's mode
// can be set in, a Surface Switch, or a Button Switch.
static bool mode_field(
    const struct tendril_hid_report_desc *rd,
    const struct tendril_hid_field *f
) {
    if (f->type != TENDRIL_HID_FEATURE || (f->flags & TENDRIL_HID_VARIABLE) == 0
     || (f->flags & TENDRIL_HID_CONSTANT) != 0) {
        return false;
    }
    for (size_t e = 0; e < f->count; e++) {
        uint32_t usage = tendril_hid_field_usage(f, e);
        bool mode = usage == DIG_DEVICE_MODE && digitiser_mode(rd, f) >= 0;
        if (mode || usage == DIG_SURFACE_SWITCH || usage == DIG_BUTTON_SWITCH) {
            return true;
        }
    }
    return false;
}

// A digitiser reports through its mouse application until put in another
// Device Mode (HID Usage Tables 1.7, 16.7), and a touch pad reports contacts
// and buttons only while its Surface Switch and Button Switch are on (16.5).
// Each feature report holding them is read first, so that its other fields
// keep their values.
static void next_mode(struct tendril_hid *hid) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    size_t prefix = rd->numbered ? 1 : 0;

    for (; hid_callbacks->digitiser != NULL && hid->mode_at < rd->num_fields; hid->mode_at++) {
        const struct tendril_hid_field *f = &rd->fields[hid->mode_at];
        if (!mode_field(rd, f)) {
            continue;
        }
        // Set already through an earlier field.
        bool seen = false;
        for (size_t j = 0; j < hid->mode_at && !seen; j++) {
            seen = rd->fields[j].report_id == f->report_id && mode_field(rd, &rd->fields[j]);
        }
        size_t size = tendril_hid_report_size(rd, TENDRIL_HID_FEATURE, f->report_id);
        if (seen || size + prefix > 0xffff) {
            continue;
        }
        hid->mode_len = size + prefix;
        hid->mode_buf = tendril_zalloc(hid->mode_len);
        if (hid->mode_buf == NULL) {
            break;
        }
        hid->mode_report = f->report_id;
        hid->mode_at++;
        uint8_t request_type = TENDRIL_DIR_IN | TENDRIL_TYPE_CLASS | TENDRIL_RECIP_INTERFACE;
        uint16_t value = (uint16_t)(TENDRIL_HID_FEATURE << 8 | f->report_id);
        ctrl(
            hid, STEP_GET_MODE, request_type, TENDRIL_HID_REQ_GET_REPORT, value, hid->mode_buf,
            hid->mode_len
        );
        return;
    }
    hid_ready(hid);
}

static void start_mode(struct tendril_hid *hid) {
    hid->mode_at = 0;
    next_mode(hid);
}

static void set_mode(struct tendril_hid *hid, int st) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    uint8_t id = hid->mode_report;
    uint8_t *buf = hid->mode_buf;
    size_t prefix = rd->numbered ? 1 : 0;
    // A report that could not be read, or one with another ID (HID 1.11
    // 7.2.1), is built anew, its other fields 0.
    if ((st != TENDRIL_OK && st != TENDRIL_ERR_SHORT) || (prefix != 0 && buf[0] != id)) {
        memset(buf, 0, hid->mode_len);
    }
    if (prefix != 0) {
        buf[0] = id;
    }
    uint8_t *report = buf + prefix;
    size_t size = hid->mode_len - prefix;
    // Device Identifier 0 sets every digitiser of the device (HID Usage Tables
    // 1.7, 16.7).
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->report_id != id || f->type != TENDRIL_HID_FEATURE
         || (f->flags & TENDRIL_HID_VARIABLE) == 0 || (f->flags & TENDRIL_HID_CONSTANT) != 0) {
            continue;
        }
        int32_t mode = digitiser_mode(rd, f);
        for (size_t e = 0; e < f->count; e++) {
            uint32_t usage = tendril_hid_field_usage(f, e);
            if (usage == DIG_DEVICE_MODE && mode >= 0) {
                tendril_hid_field_set(f, report, size, e, mode);
            } else if (usage == DIG_DEVICE_IDENTIFIER) {
                tendril_hid_field_set(f, report, size, e, 0);
            } else if (usage == DIG_SURFACE_SWITCH || usage == DIG_BUTTON_SWITCH) {
                tendril_hid_field_set(f, report, size, e, 1);
            }
        }
    }
    uint8_t request_type = TENDRIL_DIR_OUT | TENDRIL_TYPE_CLASS | TENDRIL_RECIP_INTERFACE;
    uint16_t value = (uint16_t)(TENDRIL_HID_FEATURE << 8 | id);
    ctrl(hid, STEP_SET_MODE, request_type, TENDRIL_HID_REQ_SET_REPORT, value, buf, hid->mode_len);
}

// HID 1.11 4.2 and 4.3: a keyboard or a mouse of the boot interface subclass.
static bool boot_capable(int subclass, int protocol) {
    return subclass == 1 && (protocol == 1 || protocol == 2);
}

static void start_boot(struct tendril_hid *hid) {
    hid->boot = true;
    ctrl(
        hid, STEP_SET_BOOT, TENDRIL_DIR_OUT | TENDRIL_TYPE_CLASS | TENDRIL_RECIP_INTERFACE,
        TENDRIL_HID_REQ_SET_PROTOCOL, 0, NULL,
        0
    );
}

// BEGIN FreeBSD sys/dev/hid/hkbd.c, hms.c
// A boot keyboard or mouse whose report descriptor cannot be read or parsed
// uses the boot protocol instead, as FreeBSD's sys/dev/hid/hkbd.c and hms.c
// (BSD-2-Clause) do, and has_keys() looks for keys as hkbd.c does.
static void report_fallback(struct tendril_hid *hid, int st, const char *what) {
    if (!boot_capable(hid->subclass, hid->protocol)) {
        hid_fail(hid, st, what);
        return;
    }
    LOG_WARN("HID: %s failed: %s; using the boot protocol", what, tendril_status_str(st));
    tendril_hid_free(hid->rd);
    hid->rd = NULL;
    start_boot(hid);
}

static bool has_keys(const struct tendril_hid_report_desc *rd) {
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        if (f->type == TENDRIL_HID_INPUT && (f->flags & TENDRIL_HID_CONSTANT) == 0
         && (f->usage_min >> 16) == TENDRIL_HID_PAGE_KEYBOARD) {
            return true;
        }
    }
    return false;
}
// END FreeBSD sys/dev/hid/hkbd.c, hms.c

static void init_step(struct tendril_work *work) {
    struct tendril_hid *hid = CONTAINER_OF(work, struct tendril_hid, async.work);
    int st = hid->async.status;

    if (hid->dev->gone || st == TENDRIL_ERR_NO_DEVICE) {
        hid->stopped = true;
        return;
    }
    switch (hid->step) {
        case STEP_SET_BOOT: {
            // A failure is ignored, as FreeBSD's hkbd.c does.
            const uint8_t *desc = hid->protocol == 1
                                ? boot_keyboard_desc
                                : boot_mouse_desc;
            size_t len = hid->protocol == 1
                       ? sizeof(boot_keyboard_desc)
                       : sizeof(boot_mouse_desc);
            st = tendril_hid_parse(desc, len, &hid->rd);
            if (st != TENDRIL_OK) {
                hid_fail(hid, st, "boot descriptor parsing");
                return;
            }
            set_idle(hid);
            return;
        }
        case STEP_GET_REPORT_DESC: {
            // BEGIN FreeBSD sys/dev/hid/hkbd.c, hms.c
            if (st != TENDRIL_OK && st != TENDRIL_ERR_SHORT) {
                report_fallback(hid, st, "reading the report descriptor");
                return;
            }
            st = tendril_hid_parse(hid->desc_buf, hid->ctrl.actual, &hid->rd);
            if (st != TENDRIL_OK) {
                report_fallback(hid, st, "report descriptor parsing");
                return;
            }
            // END FreeBSD sys/dev/hid/hkbd.c, hms.c
            // A boot keyboard whose report descriptor has no keys is read
            // through it like any other interface: some ignore the switch to
            // the boot protocol, and their report IDs would read as modifier
            // keys (clean-room specification).
            if (hid->subclass == 1 && hid->protocol == 1
             && !has_keys(hid->rd)) {
                LOG_INFO(
                    "HID: interface %u calls itself a boot keyboard, but its report descriptor "
                    "has no keys",
                    hid->intf->number
                );
            }
            if (hid->subclass == 1) {
                ctrl(
                    hid,
                    STEP_SET_REPORT_PROTOCOL,
                    TENDRIL_DIR_OUT | TENDRIL_TYPE_CLASS | TENDRIL_RECIP_INTERFACE,
                    TENDRIL_HID_REQ_SET_PROTOCOL,
                    1,
                    NULL,
                    0
                );
                return;
            }
            set_idle(hid);
            return;
        }
        case STEP_SET_REPORT_PROTOCOL: {
            set_idle(hid);
            return;
        }
        case STEP_SET_IDLE: {
            // Without SET_IDLE the device reports at its default rate, which
            // works too.
            if (hid->boot) {
                hid_ready(hid);
                return;
            }
            start_mode(hid);
            return;
        }
        case STEP_GET_MODE: {
            set_mode(hid, st);
            return;
        }
        case STEP_SET_MODE: {
            if (st != TENDRIL_OK) {
                LOG_INFO(
                    "HID: interface %u keeps its device mode: %s",
                    hid->intf->number, tendril_status_str(st)
                );
            }
            tendril_free(hid->mode_buf, hid->mode_len);
            hid->mode_buf = NULL;
            next_mode(hid);
            return;
        }
    }
}

// BEGIN FreeBSD sys/dev/usb/usb_hid.c
// The first HID descriptor among the interface's descriptors, before or after
// its endpoint descriptors, with room for a class descriptor entry, as
// hid_get_descriptor_from_usb() in FreeBSD's sys/dev/usb/usb_hid.c
// (BSD-2-Clause) finds it.
static const uint8_t *find_hid_descriptor(struct tendril_interface *intf) {
    size_t size;
    const uint8_t *p = tendril_interface_descriptors(intf, &size);
    const uint8_t *end = p + size;
    for (const uint8_t *q = tendril_desc_next(p, end); q != NULL; q = tendril_desc_next(q, end)) {
        if (q[1] == TENDRIL_DT_HID && q[0] >= HID_DESCRIPTOR_MIN_SIZE) {
            return q;
        }
    }
    return NULL;
}
// END FreeBSD sys/dev/usb/usb_hid.c

static bool hid_probe(struct tendril_interface *intf) {
    const struct tendril_interface_descriptor *id = tendril_interface_descriptor(intf);
    if (id->interface_class != TENDRIL_CLASS_HID) {
        return false;
    }
    uint32_t quirks = tendril_quirks(
        TENDRIL_QUIRKS_HID, hid_quirks, ARRAY_SIZE(hid_quirks), &intf->dev->desc
    );
    if ((quirks & HQ_IGNORE) != 0) {
        return false;
    }
    struct tendril_endpoint *in_ep = tendril_interface_find_endpoint(
        intf, TENDRIL_ENDPOINT_XFER_INT, TENDRIL_DIR_IN
    );
    if (in_ep == NULL) {
        return false;
    }

    size_t desc_len = 0;
    const uint8_t *hd = find_hid_descriptor(intf);
    if (hd != NULL) {
        // HID 1.11 6.2.1: (bDescriptorType, wDescriptorLength) entries from
        // offset 6.
        size_t n = hd[5];
        for (size_t i = 0; i < n && 6 + i * 3 + 2 < hd[0]; i++) {
            if (hd[6 + i * 3] == TENDRIL_DT_HID_REPORT) {
                desc_len = (size_t)hd[7 + i * 3] | (size_t)hd[8 + i * 3] << 8;
                break;
            }
        }
    }
    bool boot = boot_capable(id->interface_subclass, id->interface_protocol);
    if (desc_len == 0 && !boot) {
        LOG_WARN("HID: interface %u has no report descriptor", intf->number);
        return false;
    }

    struct tendril_hid *hid = tendril_zalloc(sizeof(struct tendril_hid));
    if (hid == NULL) {
        return false;
    }
    if (desc_len != 0) {
        hid->desc_buf = tendril_zalloc(desc_len);
        if (hid->desc_buf == NULL) {
            tendril_free(hid, sizeof(struct tendril_hid));
            return false;
        }
        hid->desc_len = desc_len;
    }
    hid->intf = intf;
    hid->dev = intf->dev;
    hid->in_ep = in_ep;
    hid->out_ep = tendril_interface_find_endpoint(
        intf, TENDRIL_ENDPOINT_XFER_INT, TENDRIL_DIR_OUT
    );
    hid->subclass = id->interface_subclass;
    hid->protocol = id->interface_protocol;
    hid->quirks = quirks;
    tendril_async_init(&hid->async, init_step);
    tendril_timer_init(&hid->retry, retry_work);
    tendril_interface_set_data(intf, hid);

    // BEGIN FreeBSD sys/dev/hid/hkbd.c
    // As FreeBSD's sys/dev/hid/hkbd.c (BSD-2-Clause) does for HQ_KBD_BOOTPROTO
    // keyboards.
    if (desc_len == 0
     || (boot
      && ((hid_flags & TENDRIL_HID_BOOT_PROTOCOL) != 0
       || (quirks & HQ_BOOT_PROTOCOL) != 0))) {
        start_boot(hid);
        return true;
    }
    // END FreeBSD sys/dev/hid/hkbd.c
    ctrl(
        hid,
        STEP_GET_REPORT_DESC,
        TENDRIL_DIR_IN | TENDRIL_TYPE_STANDARD | TENDRIL_RECIP_INTERFACE,
        TENDRIL_REQ_GET_DESCRIPTOR,
        TENDRIL_DT_HID_REPORT << 8,
        hid->desc_buf,
        (uint16_t)hid->desc_len
    );
    return true;
}

static void hid_disconnect(struct tendril_interface *intf) {
    struct tendril_hid *hid = tendril_interface_data(intf);
    struct tendril_hc *hc = intf->dev->hc;
    bool attached = hid->step == STEP_RUNNING;
    hid->stopped = true;
    hc_lock(hc);
    tendril_timer_cancel(hc, &hid->retry);
    hc_unlock(hc);
    if (attached) {
        release_all(hid);
    }
    if (attached && hid_callbacks->detach != NULL) {
        hid_callbacks->detach(hid);
    }
    hid->detached = true;
    if (hid->calls == 0) {
        hid_destroy(hid);
    }
}

static bool hid_busy(struct tendril_interface *intf) {
    struct tendril_hid *hid = tendril_interface_data(intf);
    return hid->step != STEP_RUNNING && !hid->stopped;
}

static bool hid_suspend(struct tendril_interface *intf) {
    struct tendril_hid *hid = tendril_interface_data(intf);
    struct tendril_hc *hc = intf->dev->hc;
    if (hid->stopped) {
        return true;
    }
    if (hid->step != STEP_RUNNING) {
        // Still setting the device up.
        return false;
    }
    hid->suspended = true;
    hc_lock(hc);
    tendril_timer_cancel(hc, &hid->retry);
    hc_unlock(hc);
    return true;
}

static void hid_resume(struct tendril_interface *intf) {
    struct tendril_hid *hid = tendril_interface_data(intf);
    if (!hid->suspended) {
        return;
    }
    hid->suspended = false;
    hid->errors = 0;
    // A suspend that failed after this hook leaves the input transfer in
    // flight, and its completion submits it again, as the attach callback's
    // caller and the input transfer's completion do once a callback of theirs
    // under way returns.
    if (tendril_transfer_done(&hid->in_xfer) && hid->calls == 0) {
        in_submit(hid);
    }
    if (hid->led_dirty && !hid->led_busy) {
        hid->led_dirty = false;
        tendril_hid_set_leds(hid, hid->leds);
    }
}

static struct tendril_driver hid_driver = {
    .name = "hid",
    .probe = hid_probe,
    .busy = hid_busy,
    .disconnect = hid_disconnect,
    .suspend = hid_suspend,
    .resume = hid_resume
};

void tendril_hid_register(const struct tendril_hid_callbacks *callbacks, uint32_t flags) {
    hid_callbacks = callbacks;
    hid_flags = flags;
    tendril_driver_register(&hid_driver);
}

struct tendril_interface *tendril_hid_interface(struct tendril_hid *hid) {
    return hid->intf;
}

uint32_t tendril_hid_kinds(struct tendril_hid *hid) {
    return hid->kinds;
}

bool tendril_hid_boot_protocol(struct tendril_hid *hid) {
    return hid->boot;
}

const struct tendril_hid_report_desc *tendril_hid_descriptor(struct tendril_hid *hid) {
    return hid->rd;
}

void tendril_hid_set_user(struct tendril_hid *hid, void *user) {
    hid->user = user;
}

void *tendril_hid_user(struct tendril_hid *hid) {
    return hid->user;
}

// Reports over the control pipe or the interrupt OUT endpoint

// HID 1.11 5.6: a numbered report starts with its report ID byte, which the
// driver adds or removes; the caller's buffer holds the rest.
struct report_op {
    struct tendril_transfer xfer;
    void (*get_done)(void *ctx, int status, size_t actual);
    void (*set_done)(void *ctx, int status);
    void *ctx;
    uint8_t *buf;
    size_t size;
    uint8_t id;
    size_t prefix;
    void *user_buf;
};

static void report_op_done(struct tendril_transfer *xfer) {
    struct report_op *op = xfer->context;
    int st = xfer->status;
    if (op->get_done != NULL) {
        // HID 1.11 7.2.1: the reply is the report as the interrupt pipe
        // carries it, starting with its ID byte (5.6); one with another ID is
        // not the report asked for.
        size_t n = 0;
        if (st == TENDRIL_OK && op->prefix != 0 && xfer->actual != 0 && op->buf[0] != op->id) {
            st = TENDRIL_ERR_PROTOCOL;
        } else if (xfer->actual > op->prefix) {
            n = MIN(xfer->actual - op->prefix, op->size);
        }
        memcpy(op->user_buf, op->buf + op->prefix, n);
        op->get_done(op->ctx, st, n);
    } else if (op->set_done != NULL) {
        op->set_done(op->ctx, st);
    }
    tendril_free(op->buf, op->size + 1);
    tendril_free(op, sizeof(struct report_op));
}

static struct report_op *report_op_new(uint8_t id, size_t size) {
    struct report_op *op = tendril_zalloc(sizeof(struct report_op));
    uint8_t *b = tendril_zalloc(size + 1);
    if (op == NULL || b == NULL) {
        tendril_free(op, sizeof(struct report_op));
        tendril_free(b, size + 1);
        return NULL;
    }
    op->buf = b;
    op->size = size;
    op->id = id;
    op->prefix = id != 0 ? 1 : 0;
    b[0] = id;
    return op;
}

static int report_op_submit(struct report_op *op) {
    int st = tendril_transfer_submit(&op->xfer);
    if (st != TENDRIL_OK) {
        tendril_free(op->buf, op->size + 1);
        tendril_free(op, sizeof(struct report_op));
    }
    return st;
}

int tendril_hid_get_report(
    struct tendril_hid *hid,
    int type,
    uint8_t id,
    void *buf,
    size_t size,
    void (*done)(void *ctx, int status, size_t actual),
    void *ctx
) {
    if (hid->stopped) {
        return TENDRIL_ERR_NO_DEVICE;
    }
    if (size > 0xfffe) {
        return TENDRIL_ERR_INVALID;
    }
    struct report_op *op = report_op_new(id, size);
    if (op == NULL) {
        return TENDRIL_ERR_NO_MEMORY;
    }
    op->get_done = done;
    op->ctx = ctx;
    op->user_buf = buf;
    struct tendril_transfer *xfer = &op->xfer;
    tendril_transfer_init(xfer, tendril_device_ep0(hid->dev));
    xfer->setup.request_type = TENDRIL_DIR_IN | TENDRIL_TYPE_CLASS
                             | TENDRIL_RECIP_INTERFACE;
    xfer->setup.request = TENDRIL_HID_REQ_GET_REPORT;
    xfer->setup.value = tendril_le16((uint16_t)(type << 8 | id));
    xfer->setup.index = tendril_le16(hid->intf->number);
    xfer->setup.length = tendril_le16((uint16_t)(op->prefix + size));
    xfer->buffer = op->buf;
    xfer->length = op->prefix + size;
    xfer->timeout_ms = HID_CTRL_TIMEOUT_MS;
    xfer->callback = report_op_done;
    xfer->context = op;
    return report_op_submit(op);
}

int tendril_hid_set_report(
    struct tendril_hid *hid,
    int type,
    uint8_t id,
    const void *buf,
    size_t size,
    void (*done)(void *ctx, int status),
    void *ctx
) {
    if (hid->stopped) {
        return TENDRIL_ERR_NO_DEVICE;
    }
    if (size > 0xfffe) {
        return TENDRIL_ERR_INVALID;
    }
    struct report_op *op = report_op_new(id, size);
    if (op == NULL) {
        return TENDRIL_ERR_NO_MEMORY;
    }
    memcpy(op->buf + op->prefix, buf, size);
    op->set_done = done;
    op->ctx = ctx;
    struct tendril_transfer *xfer = &op->xfer;
    // HID 1.11 4.4: output reports go to the interrupt OUT endpoint if there
    // is one.
    if (type == TENDRIL_HID_OUTPUT && hid->out_ep != NULL) {
        tendril_transfer_init(xfer, hid->out_ep);
    } else {
        tendril_transfer_init(xfer, tendril_device_ep0(hid->dev));
        xfer->setup.request_type = TENDRIL_DIR_OUT | TENDRIL_TYPE_CLASS
                                 | TENDRIL_RECIP_INTERFACE;
        xfer->setup.request = TENDRIL_HID_REQ_SET_REPORT;
        xfer->setup.value = tendril_le16((uint16_t)(type << 8 | id));
        xfer->setup.index = tendril_le16(hid->intf->number);
        xfer->setup.length = tendril_le16((uint16_t)(op->prefix + size));
        xfer->timeout_ms = HID_CTRL_TIMEOUT_MS;
    }
    xfer->buffer = op->buf;
    xfer->length = op->prefix + size;
    xfer->callback = report_op_done;
    xfer->context = op;
    return report_op_submit(op);
}

// The number, from 1, of the keyboard LED (TENDRIL_HID_LED_*) an element of a
// field sets, or 0.
static size_t led_number(const struct tendril_hid_field *f, size_t index) {
    uint32_t usage = tendril_hid_field_usage(f, index);
    size_t n = usage & 0xffff;
    if (f->type != TENDRIL_HID_OUTPUT || (f->flags & TENDRIL_HID_VARIABLE) == 0) {
        return 0;
    }
    if ((usage >> 16) != TENDRIL_HID_PAGE_LED || n < 1 || n > 5) {
        return 0;
    }
    return n;
}

static bool has_leds(const struct tendril_hid_report_desc *rd, uint8_t id) {
    for (size_t i = 0; i < rd->num_fields; i++) {
        const struct tendril_hid_field *f = &rd->fields[i];
        for (size_t e = 0; f->report_id == id && e < f->count; e++) {
            if (led_number(f, e) != 0) {
                return true;
            }
        }
    }
    return false;
}

static void led_done(void *ctx, int status);

// TENDRIL_OK once a report from rd->reports[from] on is under way, led_done()
// sending the rest, TENDRIL_ERR_UNSUPPORTED where there is none, or else the
// last one's error.
static int led_send(struct tendril_hid *hid, size_t from) {
    const struct tendril_hid_report_desc *rd = hid->rd;
    int result = TENDRIL_ERR_UNSUPPORTED;
    for (size_t r = from; r < rd->num_reports; r++) {
        uint8_t id = rd->reports[r].id;
        if (rd->reports[r].type != TENDRIL_HID_OUTPUT || !has_leds(rd, id)) {
            continue;
        }
        size_t size = (rd->reports[r].bits + 7) / 8;
        uint8_t *buf = tendril_zalloc(size);
        if (buf == NULL) {
            result = TENDRIL_ERR_NO_MEMORY;
            continue;
        }
        for (size_t i = 0; i < rd->num_fields; i++) {
            const struct tendril_hid_field *f = &rd->fields[i];
            for (size_t e = 0; f->report_id == id && e < f->count; e++) {
                size_t n = led_number(f, e);
                if (n != 0) {
                    tendril_hid_field_set(f, buf, size, e, (hid->leds >> (n - 1)) & 1);
                }
            }
        }
        hid->led_report = r;
        hid->led_busy = true;
        int st = tendril_hid_set_report(hid, TENDRIL_HID_OUTPUT, id, buf, size, led_done, hid);
        tendril_free(buf, size);
        if (st == TENDRIL_OK) {
            return st;
        }
        hid->led_busy = false;
        if (st == TENDRIL_ERR_NO_DEVICE) {
            return st;
        }
        result = st;
    }
    return result;
}

static void led_done(void *ctx, int status) {
    struct tendril_hid *hid = ctx;
    if (status == TENDRIL_ERR_CANCELLED || status == TENDRIL_ERR_SUSPENDED) {
        hid->led_dirty = true;
    }
    hid->led_busy = false;
    if (hid->suspended) {
        // The update is sent whole once the device resumes.
        hid->led_dirty = true;
        return;
    }
    if (hid->led_dirty) {
        hid->led_dirty = false;
        tendril_hid_set_leds(hid, hid->leds);
        return;
    }
    // The rest of the update.
    (void)led_send(hid, hid->led_report + 1);
}

// Sends every output report with keyboard LEDs, which a device may spread over
// several.
int tendril_hid_set_leds(struct tendril_hid *hid, uint8_t leds) {
    hid->leds = leds;
    if (hid->stopped) {
        return TENDRIL_ERR_NO_DEVICE;
    }
    if (hid->led_busy || hid->suspended) {
        // Sent once the current update finishes, or the device resumes.
        hid->led_dirty = true;
        return TENDRIL_OK;
    }
    return led_send(hid, 0);
}

#else

// ISO C wants every translation unit to declare something.
struct tendril_hid;

#endif
