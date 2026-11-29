#pragma once

#include <stdint.h>
#include <kernel/arch/x86_64/idt/idt.h>

/**
 * @brief Number of entries in the Global Descriptor Table.
 *
 * Each standard GDT descriptor occupies 8 bytes.
 */
#define GDT_ENTRIES 3

/**
 * @brief Selector for the kernel's 64-bit code segment.
 *
 * Refers to GDT entry 1 (1 * 8 = 0x08).
 */
#define GDT_KERNEL_CODE_SELECTOR 0x08

/**
 * @brief Selector for the kernel's data segment.
 *
 * Refers to GDT entry 2 (2 * 8 = 0x10).
 */
#define GDT_KERNEL_DATA_SELECTOR 0x10

/**
 * @brief GDTR (Global Descriptor Table Register) memory structure.
 *
 * Contains the size and base address of the GDT.
 *
 * @note Must be packed to ensure the structure is exactly 10 bytes
 *       in 64-bit mode, as required by the LGDT instruction.
 */
struct gdtr {
    uint16_t limit; /**< Size of the GDT in bytes minus 1. */
    uintptr_t base; /**< 64-bit linear address of the GDT. */
} __attribute__((packed));

/**
 * @brief Initializes the Global Descriptor Table.
 *
 * Constructs the GDT descriptors and prepares the GDTR structure.
 *
 */
void gdt_init(void);


/**
 * @brief Reads the CPU's current descriptor table state.
 *
 * Retrieves the current GDTR, IDTR and CS selector.
 *
 * @param gdtr Pointer to receive the current GDTR.
 * @param idtr Pointer to receive the current IDTR.
 * @param cs   Pointer to receive the current CS selector.
 */
void gdt_inspect_cpu_state(
    struct gdtr *gdtr,
    struct idtr *idtr,
    uint16_t *cs
);

/**
 * @brief Prints the entries of the currently loaded GDT.
 *
 * @param gdtr Pointer to the current GDTR.
 */
void gdt_dump(const struct gdtr *gdtr);

/**
 * @brief Returns the prepared GDTR descriptor.
 *
 * @note `gdt_init(void)` must be called once before calling this function.
 * 
 * @return Pointer to the GDTR structure.
 */
const struct gdtr *gdt_get_descriptor(void);