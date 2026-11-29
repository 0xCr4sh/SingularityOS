#pragma once
#include "framebuffer.h"

struct boot_module {
    void* address;
    uint64_t size;
};

struct boot_info {
    volatile struct framebuffer framebuffer;
    struct boot_module font;
};

int init_boot_info(struct boot_info* bi);