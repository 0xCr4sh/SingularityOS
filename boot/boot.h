/**
 * @file boot.h
 * @brief Defines boot information structures and initialization routines.
 *
 * @details Provides a central structure for storing information supplied
 *          by the bootloader that the kernel needs during initialization.
 *          Currently stores framebuffer information and the loaded font
 *          module.
 *
 * @author Ridham
 * @date 2026-10-26
 */


#pragma once


#include "framebuffer.h"
#include <kernel/firmware/acpi/rsdp.h>

/**
 * @brief Represents a module loaded into memory by the bootloader.
 *
 * @details Stores the memory address and size of a bootloader-provided
 *          module, such as the bitmap font used by the kernel console.
 *
 *          The structure does not own the memory occupied by the module.
 */
struct boot_module {
    /** @brief Base address of the loaded module. */
    void* address;

    /** @brief Size of the loaded module in bytes. */
    uint64_t size;
};

/**
 * @brief Contains information obtained from the bootloader.
 *
 * @details Groups together the resources required by the kernel during
 *          early initialization.
 */
struct boot_info {
    /** @brief Framebuffer information provided by the bootloader. */
    volatile struct framebuffer framebuffer;

    /** @brief RSDP provided by the bootloader. */
    const struct rsdp* rsdp;

    uint64_t hhdm_offset;

    /** @brief Loaded font module information. */
    struct boot_module font;
};

/**
 * @brief Initializes the kernel's boot information structure.
 *
 * @param bi Pointer to the boot information structure to initialize.
 *
 * @return 1 if all boot information was initialized successfully.
 * @return 0 if framebuffer initialization or font loading failed.
 *
 * @note The caller must provide a valid pointer to a boot_info structure.
 */
int init_boot_info(struct boot_info* bi);


/**
 * @brief Retrieves the HHDM offset from the bootloader.
 *
 * @param offset Pointer to the destination variable.
 *
 * @return 1 if retreival was successful.
 * @return 0 if retreival was unsuccessful.
 */
int get_hhdm_offset(uint64_t* offset);


/**
 * @brief Retrieves the RSDP struct from the bootloader.
 *
 * @param rsdp Receives the retreived struct.
 *
 * @return 1 if retreival was successful.
 * @return 0 if retreival was unsuccessful.
 */
int get_rsdp(const struct rsdp** rsdp);