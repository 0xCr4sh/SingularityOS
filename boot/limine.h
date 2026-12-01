/**
 * @file limine.h
 * @brief Declares interfaces for retrieving bootloader-provided resources.
 *
 * @details Provides the interface between Singularity and the Limine
 *          bootloader for accessing selected boot-time resources.
 *
 *          Implements access to:
 *
 *          - Framebuffer information provided by the Limine framebuffer
 *            response.
 *          - Font data supplied through the Limine module request.
 *          - RSDP supplied through the Limine module request.
 *
 *          This header exposes simplified interfaces that abstract
 *          the underlying Limine protocol structures.
 *
 * @note Depends on the kernel framebuffer definitions.
 *
 * @note The actual bootloader protocol definitions are provided
 *       separately by the official Limine header.
 *
 * @author ridham
 * @date 2026-10-28
 *
 * @bug No known bugs.
 */

#pragma once
#include <stddef.h>
#include <include/limine.h>
#include "framebuffer.h"
#include <kernel/firmware/acpi/rsdp.h>

/**
 * @brief Retrieves framebuffer information from Limine.
 *
 * Obtains the first available framebuffer from the Limine framebuffer
 * response and copies its properties into the supplied framebuffer
 * structure.
 *
 * @param boot_fb Pointer to the framebuffer structure to initialize.
 *
 * @return 1 if framebuffer information was successfully retrieved
 *         and initialized, or 0 if the response or framebuffer
 *         information is unavailable.
 *
 * @note Only the first framebuffer provided by Limine is used.
 * @note The framebuffer memory is not allocated or copied.
 */
int limine_framebuffer_init(volatile struct framebuffer* boot_fb);

/**
 * @brief Retrieves font data loaded by the Limine bootloader.
 *
 * Obtains the address and size of the first module supplied through
 * the Limine module request and provides them to the caller.
 *
 * @param address Pointer to a variable that receives the font data address.
 * @param size Pointer to a variable that receives the font data size in bytes.
 *
 * @return 1 if the font module was successfully retrieved,
 * @return 0 if the module response is unavailable or contains no modules.
 *
 * @note The font data is not copied. The returned address references
 *       memory provided by the bootloader.
 * @note The returned memory must remain accessible while it is in use.
 */
int limine_load_font(void** address, uint64_t* size);


/**
 * @brief Retrieves the physical address of the ACPI RSDP.
 *
 * @param address Receives the RSDP physical address.
 * @return 1 if available.
 * @return 0 if unavailable.
 */
int limine_get_rsdp_address(uint64_t* address);

/**
 * @brief Retrieves the RSDP structure.
 *
 * @param rsdp Receives the RSDP structure response.
 * 
 * @return 1 if available.
 * @return 0 if unavailable.
 */
int limine_get_rsdp_struct(const struct rsdp** rsdp);


/**
 * @brief Retrieves HHDM offset.
 *
 * @param address Receives the RHHDM offset.
 * @return 1 if available.
 * @return 0 if unavailable.
 */
int limine_get_hhdm_offset(uint64_t* offset);

/**
 * @brief Retrieves the physical memory map from Limine.
 *
 * @param response Receives the memory map response.
 *
 * @return 1 if the response is available.
 * @return 0 if the response is unavailable.
 */
int limine_get_memory_map(volatile struct limine_memmap_response** response);

/**
 * @brief Checks if base revision is supported by limine.
 *
 * @return 1 if the response is available.
 * @return 0 if the response is unavailable.
 */
int limine_base_revision_supported(void);