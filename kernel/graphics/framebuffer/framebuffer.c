/**
 * @file framebuffer.c
 * @brief Implementation of low-level framebuffer operations.
 *
 * Provides pixel drawing, framebuffer clearing, initialization,
 * and access to framebuffer metadata.
 *
 * The current implementation supports 32-bits-per-pixel framebuffers.
 */

#include "framebuffer.h"
#include <stddef.h>
#include <kernel/lib/memory/memory.h>

/**
 * @brief Active framebuffer used by the kernel.
 *
 * Set by framebuffer_inject() after validating the supplied
 * framebuffer structure.
 */
static volatile struct framebuffer *screen = NULL;


bool framebuffer_inject(volatile struct framebuffer *fb)
{
    /* Reject missing framebuffer metadata or memory. */
    if (fb == NULL || fb->address == NULL)
        return false;

    /* This implementation currently supports only 32-bpp framebuffers. */
    if (fb->bpp != 32)
        return false;

    /*
     * Ensure each scanline has enough space for all its pixels.
     * Pitch may include padding beyond the visible pixel data.
     */
    if (fb->pitch < fb->width * sizeof(uint32_t))
        return false;

    screen = fb;
    return true;
}


void framebuffer_putpixel(uint64_t x, uint64_t y, uint32_t color)
{
    /* Do nothing if the framebuffer has not been initialized. */
    if (screen == NULL)
        return;

    /* Ignore coordinates outside the visible framebuffer. */
    if (x >= screen->width || y >= screen->height)
        return;

    /*
     * Locate the start of the requested scanline.
     * Pitch is measured in bytes, not pixels.
     */
    volatile uint32_t *row =
        (volatile uint32_t *)(screen->address + y * screen->pitch);

    /* Write the pixel at horizontal position x. */
    row[x] = color;
}


void framebuffer_clear(uint32_t color)
{
    if (!screen->address) return;

    memset_dword(
        (void *)screen->address,
        color,
        screen->height * screen->width
    );
}


uint64_t get_framebuffer_width(void)
{
    return screen ? screen->width : 0;
}


uint64_t get_framebuffer_height(void)
{
    return screen ? screen->height : 0;
}


uint64_t get_framebuffer_bpp(void)
{
    return screen ? screen->bpp : 0;
}


uint64_t get_framebuffer_pitch(void)
{
    return screen ? screen->pitch : 0;
}


volatile uint8_t *get_framebuffer_address(void)
{
    return screen ? screen->address : NULL;
}


volatile const struct framebuffer *get_framebuffer_struct(void)
{
    return screen;
}