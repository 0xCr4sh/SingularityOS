#pragma once
#include "framebuffer.h"

int limine_framebuffer_init(volatile struct framebuffer* boot_fb);

int limint_load_font(void** address, uint64_t* size);