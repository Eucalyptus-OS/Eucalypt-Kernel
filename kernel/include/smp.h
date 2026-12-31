#pragma once

#include <stdbool.h>
#include <limine.h>

int smp_init(struct limine_mp_response *mp_response);

// Per-CPU setup implemented in main.c.
void enable_sse(void);
bool setup_framebuffer_pat(void);