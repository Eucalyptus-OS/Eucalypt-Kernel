#include <stdint.h>
#include <stdbool.h>
#include <limine.h>
#include <cpu.h>
#include <smp.h>
#include <gdt.h>
#include <idt.h>
#include <apic.h>
#include <mm/page.h>
#include <multitasking/sched.h>
#include <logging/print.h>

struct cpu cpus[MAX_CPUS];

// Big kernel lock: id of the owning CPU, or -1.
static int owner = -1;

void bkl_lock(void) {
    struct cpu *c = this_cpu();
    if (__atomic_load_n(&owner, __ATOMIC_RELAXED) == (int)c->id) {
        c->depth++;
        return;
    }
    int expected = -1;
    while (!__atomic_compare_exchange_n(&owner, &expected, (int)c->id, false,
                                        __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) {
        expected = -1;
        __asm__ volatile ("pause");
    }
    c->depth = 1;
}

void bkl_release_all(void) {
    this_cpu()->depth = 0;
    __atomic_store_n(&owner, -1, __ATOMIC_RELEASE);
}

void bkl_unlock(void) {
    if (--this_cpu()->depth == 0)
        __atomic_store_n(&owner, -1, __ATOMIC_RELEASE);
}

// The caller may resume on a different CPU, so this_cpu() is re-read.
void kernel_wait(void) {
    int depth = this_cpu()->depth;
    bkl_release_all();
    __asm__ volatile ("sti; hlt; cli");
    bkl_lock();
    this_cpu()->depth = depth;
}

static uint8_t ap_stacks[MAX_CPUS][16384] __attribute__((aligned(16)));
static uint64_t cpus_online = 1; // the boot CPU

static void ap_main(struct cpu *c) {
    gdt_init(c);
    syscall_setup();
    idt_load();
    setup_framebuffer_pat();
    enable_sse();
    lapic_init_local();
    __atomic_add_fetch(&cpus_online, 1, __ATOMIC_RELEASE);

    for (;;) {
        bkl_lock();
        schedule();
        bkl_unlock();
        __asm__ volatile ("sti; hlt; cli");
    }
}

// Leave the bootloader's page tables and stack for the kernel's own.
static void ap_entry(struct limine_mp_info *info) {
    struct cpu *c = (struct cpu *)info->extra_argument;
    void *stack = ap_stacks[c->id] + sizeof(ap_stacks[0]);
    __asm__ volatile ("cli; mov %0, %%cr3; mov %1, %%rsp; xor %%ebp, %%ebp; call *%2"
                      :: "r"(kernel_pml4), "r"(stack), "r"(ap_main), "D"(c)
                      : "memory");
    __builtin_unreachable();
}

int smp_init(struct limine_mp_response *mp_response) {
    if (!mp_response || !mp_response->cpu_count)
        return -1;

    uint64_t next_id = 1;
    for (uint64_t i = 0; i < mp_response->cpu_count && next_id < MAX_CPUS; i++) {
        struct limine_mp_info *info = mp_response->cpus[i];
        if (info->lapic_id == mp_response->bsp_lapic_id)
            continue;

        cpus[next_id].id = next_id;
        info->extra_argument = (uint64_t)&cpus[next_id];
        next_id++;
        __atomic_store_n(&info->goto_address, ap_entry, __ATOMIC_SEQ_CST);
    }

    while (__atomic_load_n(&cpus_online, __ATOMIC_ACQUIRE) < next_id)
        __asm__ volatile ("pause");

    print("SMP: %d CPUs online\n", (int)next_id);
    return 0;
}