/**
 * @file limine.c
 * @brief Implements communication with the Limine bootloader.
 *
 * @details Provides the bootloader request declarations and
 *          implementations required to retrieve selected resources
 *          from Limine.
 *
 *          Declares the required Limine request markers, base revision,
 *          framebuffer request, and module request in their designated
 *          linker sections.
 *
 *          Implements the following operations:
 *
 *          - Framebuffer retrieval: Obtains framebuffer properties
 *            from the Limine framebuffer response and transfers them
 *            into the kernel framebuffer structure.
 *
 *          - Font module retrieval: Obtains the address and size of
 *            the first loaded module supplied through the Limine
 *            module response.
 *
 *          These operations allow the kernel to access bootloader-
 *          provided resources without directly managing the underlying
 *          boot protocol structures throughout the kernel.
 *
 * @note Uses the official Limine protocol definitions.
 *
 * @note The framebuffer and font data are provided by the bootloader.
 *       This module does not allocate or copy their underlying memory.
 *
 * @warning Limine requests must remain present in the designated
 *          linker sections and must not be removed by the compiler
 *          or linker.
 *
 * @author ridham
 * @date 2026-10-28
 *
 * @bug No known bugs.
 */


#include <include/limine.h>
#include "limine.h"
#include "boot.h"

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_module_request font_request = {
    .id = LIMINE_MODULE_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_rsdp_request rsdp_request = {
    .id = LIMINE_RSDP_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

int limine_framebuffer_init(volatile struct framebuffer* boot_fb)
{
    if (framebuffer_request.response == 0)
        return 0;

    struct limine_framebuffer_response *response =
        framebuffer_request.response;

    if (response->framebuffer_count == 0 ||
        response->framebuffers      == 0 ||
        response->framebuffers[0]   == 0)
        return 0;


    

    struct limine_framebuffer *fb = response->framebuffers[0];

    *boot_fb = (volatile struct framebuffer) {
        .address = fb->address,
        .width = fb->width,
        .height = fb->height,
        .pitch = fb->pitch,
        .bpp = fb->bpp,
    };

    return 1;
}


int limine_load_font(void** address, uint64_t* size)
{
    if (font_request.response == 0 || font_request.response->module_count == 0) {
        // Font module wasn't loaded.
        return 0;
    }

    struct limine_file *font_file = font_request.response->modules[0];

    const uint8_t *font_data = font_file->address;
    uint64_t font_size = font_file->size;

    *address = (void*)font_data;
    *size = font_size;

    return 1;
}


int limine_get_rsdp_address(uint64_t* address)
{
    if (!address || !rsdp_request.response)
        return 0;

    if (!rsdp_request.response->address)
        return 0;

    *address = (uint64_t)(uintptr_t)rsdp_request.response->address;

    return 1;
}


int limine_get_hhdm_offset(uint64_t* offset)
{
    if (!offset || !hhdm_request.response)
        return 0;

    *offset = hhdm_request.response->offset;
    return 1;
}


int limine_get_memory_map(volatile struct limine_memmap_response** response)
{
    if (!response || !memmap_request.response)
        return 0;

    *response = memmap_request.response;

    return 1;
}


int limine_base_revision_supported(void)
{
    return LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision);
}


int limine_get_rsdp_struct(const struct rsdp** rsdp)
{
    uint64_t rsdp_addr   = 0;

    if (!limine_get_rsdp_address(&rsdp_addr))  return 0;

    *rsdp = (const struct rsdp*)(uintptr_t)rsdp_addr;

    return 1;
}