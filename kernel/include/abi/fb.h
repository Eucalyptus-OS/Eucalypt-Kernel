#pragma once

#include <stdint.h>

// Linux-compatible framebuffer ABI for /dev/fb0.
//
// Shared between the kernel and userspace (installed as <abi/fb.h>, and wrapped
// by <linux/fb.h> so unmodified Linux fb clients such as Nano-X's scr_fb.c can
// find the names they expect).
//
// Layout matches Linux x86_64 <linux/fb.h> byte for byte:
//   sizeof(struct fb_var_screeninfo) == 160
//   sizeof(struct fb_fix_screeninfo) == 80
//
// Why two structs? fb_var_screeninfo holds the "variable" video mode parameters
// (resolution, bits_per_pixel, color bitfield offsets/lengths). fb_fix_screeninfo
// holds the "fixed" properties of the framebuffer memory, most importantly
// line_length (row pitch in bytes) and smem_len (total bytes). Clients that draw
// rows into mmap'd memory MUST use line_length for the stride, not
// xres * (bits_per_pixel / 8), because pitch can include padding.

// ioctl(fd, request, struct_ptr) requests accepted by /dev/fb0.
// Both return 0 on success or a negative errno (mlibc's ioctl() wrapper turns
// that into -1 and sets errno). Setting modes / hardware palettes is not
// supported: unknown or unsupported requests fail with -ENOTTY (ENOTTY).
#define FBIOGET_VSCREENINFO 0x4600  // arg: struct fb_var_screeninfo*
#define FBIOPUT_VSCREENINFO 0x4601  // unsupported (-ENOTTY)
#define FBIOGET_FSCREENINFO 0x4602  // arg: struct fb_fix_screeninfo*

// fb_fix_screeninfo.type values
#define FB_TYPE_PACKED_PIXELS          0
#define FB_TYPE_PLANES                 1
#define FB_TYPE_INTERLEAVED_PLANES     2
#define FB_TYPE_TEXT                   3
#define FB_TYPE_VGA_PLANES             4
#define FB_TYPE_FOURCC                 5

// fb_fix_screeninfo.visual values
#define FB_VISUAL_MONO01               0
#define FB_VISUAL_MONO10               1
#define FB_VISUAL_TRUECOLOR            2
#define FB_VISUAL_PSEUDOCOLOR          3
#define FB_VISUAL_DIRECTCOLOR          4
#define FB_VISUAL_STATIC_PSEUDOCOLOR   5
#define FB_VISUAL_FOURCC               6

// fb_fix_screeninfo.accel values (subset)
#define FB_ACCEL_NONE                  0

// fb_var_screeninfo.activate values (subset)
#define FB_ACTIVATE_NOW                0

// fb_var_screeninfo.vmode values (subset)
#define FB_VMODE_NONINTERLACED         0

// One color channel's position inside a pixel. For 32-bit little-endian XRGB8888
// (the usual Limine/OVMF mode), red is offset 16 length 8, green 8/8, blue 0/8,
// which corresponds to a uint32_t pixel value of 0x00RRGGBB.
struct fb_bitfield {
    uint32_t offset;    // bit position of the channel's least significant bit
    uint32_t length;    // number of bits in the channel (0 = channel absent)
    uint32_t msb_right; // 0 = normal MSB-left bitfield order
};

struct fb_var_screeninfo {
    uint32_t xres;          // visible width in pixels
    uint32_t yres;          // visible height in pixels
    uint32_t xres_virtual;  // virtual (panning) width; equals xres here
    uint32_t yres_virtual;  // virtual height; equals yres here
    uint32_t xoffset;       // virtual scroll offset (always 0)
    uint32_t yoffset;       // virtual scroll offset (always 0)

    uint32_t bits_per_pixel; // bits per pixel (e.g. 32)
    uint32_t grayscale;      // 0 = color, nonzero = grayscale

    struct fb_bitfield red;
    struct fb_bitfield green;
    struct fb_bitfield blue;
    struct fb_bitfield transp;  // alpha channel (length 0 = opaque)

    uint32_t nonstd;    // non-standard pixel format flag (0)
    uint32_t activate;  // FB_ACTIVATE_* (FB_ACTIVATE_NOW)
    uint32_t height;    // physical display height in mm (0 = unknown)
    uint32_t width;     // physical display width in mm (0 = unknown)

    uint32_t accel_flags; // obsolete in Linux, kept for ABI layout

    // CRT timing fields: zeroed for fixed GOP/framebuffer modes, kept so
    // the struct has the exact Linux 160-byte layout.
    uint32_t pixclock;
    uint32_t left_margin;
    uint32_t right_margin;
    uint32_t upper_margin;
    uint32_t lower_margin;
    uint32_t hsync_len;
    uint32_t vsync_len;
    uint32_t sync;
    uint32_t vmode;
    uint32_t rotate;
    uint32_t colorspace;
    uint32_t reserved[4];
};

struct fb_fix_screeninfo {
    char     id[16];        // driver identification string (NUL-terminated)
    uint64_t smem_start;    // physical base address of the framebuffer
    uint32_t smem_len;      // size of the framebuffer memory in bytes
    uint32_t type;          // FB_TYPE_* (FB_TYPE_PACKED_PIXELS)
    uint32_t type_aux;      // plane interleave (0 for packed pixels)
    uint32_t visual;        // FB_VISUAL_* (FB_VISUAL_TRUECOLOR)
    uint16_t xpanstep;      // horizontal pan step (0 = no hardware panning)
    uint16_t ypanstep;      // vertical pan step (0 = no hardware panning)
    uint16_t ywrapstep;     // vertical wrap step (0 = no hardware wrap)
    uint32_t line_length;   // row stride in bytes (pitch) -- use this per row!
    uint64_t mmio_start;    // MMIO register base (0 = none exposed)
    uint32_t mmio_len;      // MMIO register length (0 = none exposed)
    uint32_t accel;         // FB_ACCEL_* (FB_ACCEL_NONE)
    uint16_t capabilities;  // FB_CAP_* flags (0)
    uint16_t reserved[2];   // padding to match Linux's 80-byte layout
};
