#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <mm/memory.h>
#include <mm/heap.h>
#include <mm/frame.h>
#include <mm/hhdm.h>
#include <mm/page.h>
#include <pci.h>
#include <portio.h>
#include <sync/spinlock.h>
#include <logging/print.h>
#include <apic.h>
#include <tendril/glue.h>
#include "usb_internal.h"

// Simple monotonic time source. Uses TSC scaled by an assumed 2GHz rate.
// This is coarse but continuous (required by tendril_delay_us busy-wait).
static inline uint64_t rdtsc(void) {
    uint32_t lo, hi;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

static uint64_t tsc_divisor = 2; // ns ~= tsc / tsc_divisor (assume ~2GHz)

uint64_t tendril_glue_time_ns(void) {
    return rdtsc() / tsc_divisor;
}

// General purpose memory.
void *tendril_glue_alloc(size_t size) {
    if (size == 0) size = 1;
    return kmalloc((uintptr_t)size);
}

void tendril_glue_free(void *ptr, size_t size) {
    (void)size;
    kfree(ptr);
}

// DMA memory: physically contiguous pages, identity-mapped in HHDM.
void *tendril_glue_dma_alloc(void *ctx, size_t size, size_t align, bool dma32, uint64_t *dma) {
    (void)ctx;
    (void)align;
    if (size == 0) size = 1;
    size_t pages = (size + PAGE_SIZE - 1) / PAGE_SIZE;
    uintptr_t phys = frame_alloc_contig((uint64_t)pages);
    if (phys == 0)
        return NULL;
    if (dma32 && (phys + pages * PAGE_SIZE) > 0x100000000ULL) {
        // Out of <4G range: free and fail (simple allocator has no range constraint).
        for (size_t i = 0; i < pages; i++)
            frame_free(phys + i * PAGE_SIZE);
        return NULL;
    }
    void *virt = phys_to_virt(phys);
    memset(virt, 0, pages * PAGE_SIZE);
    *dma = (uint64_t)phys;
    return virt;
}

void tendril_glue_dma_free(void *ctx, void *ptr, size_t size) {
    (void)ctx;
    if (ptr == NULL) return;
    if (size == 0) size = 1;
    size_t pages = (size + PAGE_SIZE - 1) / PAGE_SIZE;
    uintptr_t phys = virt_to_phys(ptr);
    for (size_t i = 0; i < pages; i++)
        frame_free(phys + i * PAGE_SIZE);
}

// DMA map: return 0 to force bounce buffers (safe, simple).
size_t tendril_glue_dma_map(void *ctx, void *ptr, size_t size, int dir, uint64_t *dma) {
    (void)ctx; (void)ptr; (void)size; (void)dir; (void)dma;
    return 0;
}

void tendril_glue_dma_unmap(void *ctx, void *ptr, size_t size, int dir, uint64_t dma) {
    (void)ctx; (void)ptr; (void)size; (void)dir; (void)dma;
}

void tendril_glue_dma_barrier(void) {
    __asm__ volatile("mfence" ::: "memory");
}

// Register access. ctx selects MMIO vs IO space (UHCI uses IO space).
uint8_t tendril_glue_read8(void *ctx, uint32_t offset) {
    struct usb_hc_ctx *c = ctx;
    if (c->is_io) return inb((uint16_t)(c->io_base + offset));
    return *(volatile uint8_t *)(c->mmio_base + offset);
}

uint16_t tendril_glue_read16(void *ctx, uint32_t offset) {
    struct usb_hc_ctx *c = ctx;
    if (c->is_io) return inw((uint16_t)(c->io_base + offset));
    return *(volatile uint16_t *)(c->mmio_base + offset);
}

uint32_t tendril_glue_read32(void *ctx, uint32_t offset) {
    struct usb_hc_ctx *c = ctx;
    if (c->is_io) return inl((uint16_t)(c->io_base + offset));
    return *(volatile uint32_t *)(c->mmio_base + offset);
}

void tendril_glue_write8(void *ctx, uint32_t offset, uint8_t value) {
    struct usb_hc_ctx *c = ctx;
    if (c->is_io) { outb((uint16_t)(c->io_base + offset), value); return; }
    *(volatile uint8_t *)(c->mmio_base + offset) = value;
}

void tendril_glue_write16(void *ctx, uint32_t offset, uint16_t value) {
    struct usb_hc_ctx *c = ctx;
    if (c->is_io) { outw((uint16_t)(c->io_base + offset), value); return; }
    *(volatile uint16_t *)(c->mmio_base + offset) = value;
}

void tendril_glue_write32(void *ctx, uint32_t offset, uint32_t value) {
    struct usb_hc_ctx *c = ctx;
    if (c->is_io) { outl((uint16_t)(c->io_base + offset), value); return; }
    *(volatile uint32_t *)(c->mmio_base + offset) = value;
}

// PCI config space.
uint8_t tendril_glue_pci_read8(void *ctx, uint16_t offset) {
    struct usb_hc_ctx *c = ctx;
    return pci_config_read_byte(c->bus, c->dev, c->func, (uint8_t)offset);
}

uint16_t tendril_glue_pci_read16(void *ctx, uint16_t offset) {
    struct usb_hc_ctx *c = ctx;
    return pci_config_read_word(c->bus, c->dev, c->func, (uint8_t)offset);
}

uint32_t tendril_glue_pci_read32(void *ctx, uint16_t offset) {
    struct usb_hc_ctx *c = ctx;
    return pci_config_read_dword(c->bus, c->dev, c->func, (uint8_t)offset);
}

void tendril_glue_pci_write8(void *ctx, uint16_t offset, uint8_t value) {
    struct usb_hc_ctx *c = ctx;
    uint16_t w = pci_config_read_word(c->bus, c->dev, c->func, (uint8_t)(offset & ~1u));
    if (offset & 1) w = (w & 0x00FF) | ((uint16_t)value << 8);
    else            w = (w & 0xFF00) | value;
    pci_config_write_word(c->bus, c->dev, c->func, (uint8_t)(offset & ~1u), w);
}

void tendril_glue_pci_write16(void *ctx, uint16_t offset, uint16_t value) {
    struct usb_hc_ctx *c = ctx;
    pci_config_write_word(c->bus, c->dev, c->func, (uint8_t)offset, value);
}

void tendril_glue_pci_write32(void *ctx, uint16_t offset, uint32_t value) {
    struct usb_hc_ctx *c = ctx;
    pci_config_write_dword(c->bus, c->dev, c->func, (uint8_t)offset, value);
}

bool tendril_glue_pci_find_read8(void *ctx, uint16_t vendor, uint16_t device, uint16_t offset, uint8_t *value) {
    (void)ctx;
    for (uint16_t bus = 0; bus < 256; bus++) {
        for (uint8_t dev = 0; dev < 32; dev++) {
            uint16_t v = pci_check_vendor((uint8_t)bus, dev, 0);
            if (v == PCI_VENDOR_NONE) continue;
            uint8_t header = pci_get_header_type((uint8_t)bus, dev, 0);
            uint8_t funcs = (header & 0x80) ? 8 : 1;
            for (uint8_t func = 0; func < funcs; func++) {
                if (pci_check_vendor((uint8_t)bus, dev, func) == PCI_VENDOR_NONE) continue;
                uint16_t dv = pci_get_device_id((uint8_t)bus, dev, func);
                uint16_t vv = pci_check_vendor((uint8_t)bus, dev, func);
                if (vv == vendor && dv == device) {
                    *value = pci_config_read_byte((uint8_t)bus, dev, func, (uint8_t)offset);
                    return true;
                }
            }
        }
    }
    return false;
}

// Per-controller lock.
void tendril_glue_lock(void *ctx) {
    struct usb_hc_ctx *c = ctx;
    spinlock_acquire(&c->lock);
}

void tendril_glue_unlock(void *ctx) {
    struct usb_hc_ctx *c = ctx;
    spinlock_release(&c->lock);
}

void tendril_glue_log(int level, const char *message) {
    const char *name = "info";
    if (level == TENDRIL_LOG_ERROR) name = "error";
    else if (level == TENDRIL_LOG_WARN) name = "warn";
    else if (level == TENDRIL_LOG_DEBUG) name = "debug";
    else if (level == TENDRIL_LOG_TRACE) name = "trace";
    print("tendril[%s]: %s\n", name, message);
}
