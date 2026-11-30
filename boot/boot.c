/**
 * @file boot.c
 * @brief Implements boot information initialization.
 *
 * @details Collects bootloader-provided resources required by the kernel,
 *          including framebuffer information and the font module.
 *
 *          Uses the Limine interface to retrieve these resources and
 *          populate the kernel's boot_info structure.
 *
 * @author Ridham
 * @date 2026-10-28
 */

#include "boot.h"
#include "limine.h"

int init_boot_info(struct boot_info* bi)
{
    if (!limine_framebuffer_init(&bi->framebuffer))
    {
        return 0;
    }

    if (!limint_load_font(&bi->font.address, &bi->font.size))
    {
        return 0;
    }

    return 1;
}