#pragma once

#include <stdint.h>

struct framebuffer
{
    volatile uint8_t* address;
    uint64_t width;
    uint64_t height;
    uint64_t pitch;
    uint16_t bpp;
};