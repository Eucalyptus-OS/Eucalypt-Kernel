#pragma once
// Per-CPU data and the big kernel lock.

#include <stdint.h>

#define MAX_CPUS 64

struct tcb;

struct tss {
    uint32_t reserved0;
    uint64_t rsp0, rsp1, rsp2;
    uint64_t ist[8];      // ist[0] is reserved, then IST1-7
    uint64_t reserved1;
    uint16_t reserved2, iomap_base;
} __attribute__((packed));

struct cpu {
    struct cpu *self;     // gs:0
    struct tcb *current;  // gs:8
    uint32_t id;          // 0 = boot CPU
    int depth;            // kernel lock depth
    uint8_t gdt[8][8];
    struct tss tss;
};

extern struct cpu cpus[MAX_CPUS];

static inline struct cpu *this_cpu(void) {
    struct cpu *c;
    __asm__ volatile ("mov %%gs:0, %0" : "=r"(c));
    return c;
}

#define current_tcb (this_cpu()->current)

void bkl_lock(void);        // interrupts must be off
void bkl_unlock(void);
void bkl_release_all(void);
void kernel_wait(void);     // halt without holding the lock