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
#include <kernel/firmware/acpi/acpi.h>


int init_boot_info(struct boot_info* bi)
{
    if (!limine_framebuffer_init(&bi->framebuffer))
    {
        return 0;
    }

    if (!limine_load_font(&bi->font.address, &bi->font.size))
    {
        return 0;
    }

    if (!limine_get_hhdm_offset(&bi->hhdm_offset))
    {
        return 0;
    }

    if (!limine_get_rsdp_struct(&bi->rsdp))
    {
        return 0;
    }

    if (!acpi_validate_rsdp(bi->rsdp))
    {
        return 0;
    }

    return 1;
}


int get_hhdm_offset(uint64_t* offset)
{
    if (!limine_get_hhdm_offset(offset))
    {
        return 0;
    }
    return 1;
}


int get_rsdp(const struct rsdp** rsdp)
{
    if (!limine_get_rsdp_struct(rsdp))
    {
        return 0;
    }
    return 1;
}