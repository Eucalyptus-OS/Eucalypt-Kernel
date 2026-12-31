#include <stdint.h>
#include <gdt.h>
#include <cpu.h>

extern void reload();

// Operand for LGDT: packed so it can be loaded straight from memory.
struct gdtr {
    uint16_t limit;
    uint64_t base;
} __attribute__ ((packed));

// Encode a 32-bit-flavored flat segment descriptor into entry `index`.
static inline void set_descriptor(uint8_t (*gdt)[8], uint8_t index, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
    uint8_t *target = gdt[index];

    target[0] = limit & 0xFF;
    target[1] = (limit >> 8) & 0xFF;
    target[6] = (limit >> 16) & 0x0F;
    target[2] = base & 0xFF;
    target[3] = (base >> 8) & 0xFF;
    target[4] = (base >> 16) & 0xFF;
    target[7] = (base >> 24) & 0xFF;
    target[5] = access;
    target[6] |= (flags << 4);
}

// Encode a 64-bit TSS descriptor across two GDT entries (base high/low).
static inline void set_tss_descriptor(uint8_t (*gdt)[8], uint8_t index, uint64_t base, uint32_t limit, uint8_t access) {
    set_descriptor(gdt, index, (uint32_t)(base & 0xFFFFFFFF), limit, access, 0x0);

    uint8_t *target = gdt[index + 1];

    uint32_t base_hi = (uint32_t)(base >> 32); // The upper 32 bits of the TSS base
    target[0] = base_hi & 0xFF;
    target[1] = (base_hi >> 8) & 0xFF;
    target[2] = (base_hi >> 16) & 0xFF;
    target[3] = (base_hi >> 24) & 0xFF;

    target[4] = 0;
    target[5] = 0;
    target[6] = 0;
    target[7] = 0;
}

// Read a model-specific register selected in ECX.
static inline uint64_t rdmsr(uint32_t msr) {
    uint32_t lo, hi;
    asm volatile ("rdmsr" : "=a"(lo), "=d"(hi) : "c"(msr));
    return ((uint64_t)hi << 32) | lo;
}

// Write a model-specific register (value split across EDX:EAX).
static inline void wrmsr(uint32_t msr, uint64_t value) {
    asm volatile ("wrmsr" : : "c"(msr), "a"((uint32_t)(value & 0xFFFFFFFF)),
                  "d"((uint32_t)(value >> 32)) : "memory");
}

// Build this CPU's GDT and TSS, load them, and point GS at its per-CPU data.
void gdt_init(struct cpu *c) {
    // Layout: null(0), kernel code/data(1,2), user data/code(3,4), TSS(5,6).
    set_descriptor(c->gdt, 0, 0, 0, 0, 0);
    set_descriptor(c->gdt, 1, 0, 0xFFFFFFFF, 0x9A, 0xA);
    set_descriptor(c->gdt, 2, 0, 0xFFFFFFFF, 0x92, 0xC);
    set_descriptor(c->gdt, 3, 0, 0xFFFFFFFF, 0xF2, 0xC);
    set_descriptor(c->gdt, 4, 0, 0xFFFFFFFF, 0xFA, 0xA);

    c->tss.iomap_base = sizeof(struct tss);
    set_tss_descriptor(c->gdt, 5, (uint64_t)&c->tss, sizeof(struct tss) - 1, 0x89);

    struct gdtr ptr = {
        .limit = sizeof(c->gdt) - 1,
        .base = (uint64_t)&c->gdt
    };
    asm volatile ("lgdt %0" :: "m"(ptr));
    uint16_t tss_selector = 0x28;
    asm volatile ("ltr %0" :: "r"(tss_selector));
    reload();

    // reload() zeroes the GS base, so set it afterwards.
    c->self = c;
    wrmsr(0xC0000101, (uint64_t)c); // GS_BASE
    wrmsr(0xC0000102, 0);           // KERNEL_GS_BASE (user value)
}

// Set the kernel stack used on entry from ring 3 on this CPU.
void tss_set_kernel_stack(uintptr_t rsp0) {
    this_cpu()->tss.rsp0 = rsp0;
}

extern void syscall_entry_stub();

// Turn on SYSCALL/SYSRET and wire LSTAR to the assembly entry stub.
void syscall_setup() {
    // EFER.SCE enables SYSCALL; the other writes configure it below.
    uint64_t efer = rdmsr(0xC0000080);
    wrmsr(0xC0000080, efer | 1);
    // STAR: kernel CS 0x08 and user CS 0x08|3 used by SYSCALL/SYSRET.
    wrmsr(0xC0000081, 0x0008000800000000ULL);
    // LSTAR: code address SYSCALL jumps to inside the kernel.
    wrmsr(0xC0000082, (uint64_t)&syscall_entry_stub);
    // SFMASK: clear IF and DF on entry.
    wrmsr(0xC0000084, 0x600);
}