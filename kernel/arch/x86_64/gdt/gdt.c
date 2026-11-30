/**
 * @file gdt.c
 * @brief Implements Global Descriptor Table management for x86-64.
 *
 * @details Provides functionality for constructing and loading the
 *          Global Descriptor Table (GDT), inspecting the CPU's current
 *          descriptor table state, and dumping GDT entries for debugging.
 *
 *          Also implements the installation of a 64-bit Task State
 *          Segment (TSS) descriptor into the GDT.
 *
 *          The GDT contains the null descriptor, kernel code segment,
 *          kernel data segment, and a two-slot TSS descriptor.
 *
 * @author ridham
 * @date 2026-11-1
 *
 * @note The GDT is loaded using the architecture-specific
 *       `gdt_load` assembly routine.
 *
 * @note The TSS descriptor occupies two consecutive 8-byte entries.
 *
 * @bug No known bugs.
 */


#include "gdt.h"
#include <stddef.h>
#include <kernel/graphics/console/console.h>
#include <kernel/driver/serial/serial.h>


/**
 * @brief Loads the provided GDT into the CPU.
 *
 * Loads GDTR and reloads the segment registers.
 * 
 *
 * @param descriptor Pointer to the GDTR descriptor.
 */
extern void gdt_load(const struct gdtr *descriptor);


/**
 * @brief The Global Descriptor Table.
 *
 * Contains the null descriptor, kernel code descriptor,
 * and kernel data descriptor.
 */
static uint64_t gdt[GDT_ENTRIES];

/**
 * @brief GDTR descriptor used when loading the GDT.
 *
 * Stores the GDT's size and base address for the LGDT instruction.
 */
static struct gdtr gdt_descriptor;


void gdt_init(void)
{
    /** @brief Entry 0: Null descriptor. */
    gdt[0] = 0x0000000000000000;

    /**
     * @brief Entry 1: Kernel code descriptor.
     *
     * Present, Ring 0, executable, readable, 64-bit code segment.
     */
    gdt[1] = 0x00AF9A000000FFFF;

    /**
     * @brief Entry 2: Kernel data descriptor.
     *
     * Present, Ring 0, writable data segment.
     */
    gdt[2] = 0x00CF92000000FFFF;

    /* Prepare the GDTR limit (GDT size minus 1). */
    gdt_descriptor.limit = sizeof(gdt) - 1;

    /* Store the GDT's address for the GDTR. */
    gdt_descriptor.base = (uintptr_t)gdt;

    gdt_load(&gdt_descriptor);
}


void gdt_inspect_cpu_state(
    struct gdtr *gdtr,
    struct idtr *idtr,
    uint16_t *cs
)
{
    /* Read the current Global Descriptor Table Register. */
    __asm__ volatile ("sgdt %0" : "=m" (*gdtr));

    /* Read the current Interrupt Descriptor Table Register. */
    __asm__ volatile ("sidt %0" : "=m" (*idtr));

    /* Read the current Code Segment selector. */
    __asm__ volatile ("mov %%cs, %0" : "=r" (*cs));
}


void gdt_dump(const struct gdtr *gdtr)
{
    const volatile uint64_t *entries =
        (const volatile uint64_t *)gdtr->base;

    size_t count = (gdtr->limit + 1) / sizeof(uint64_t);

    for (size_t i = 0; i < count; i++)
    {
        console_printf("GDT[%lld] = %p\n", i, entries[i]);
        serial_printf("GDT[%lld] = %p\n", i, entries[i]);
    }
}


const struct gdtr *gdt_get_descriptor(void)
{
    return &gdt_descriptor;
}


void gdt_set_tss(uint64_t base, uint32_t limit)
{
    uint64_t low = 0;
    uint64_t high = 0;

    /* Lower 16 bits of the limit. */
    low |= (uint64_t)(limit & 0xFFFF);

    /* Lower 24 bits of the base address. */
    low |= (base & 0xFFFFFF) << 16;

    /* Access byte: Present, Ring 0, Available 64-bit TSS. */
    low |= 0x89ULL << 40;

    /* Upper 4 bits of the limit. */
    low |= ((uint64_t)(limit >> 16) & 0xF) << 48;

    /* Upper 8 bits of the lower descriptor's base address. */
    low |= ((base >> 24) & 0xFF) << 56;

    /* Upper 32 bits of the base address. */
    high = base >> 32;

    /* Install the two descriptor halves. */
    gdt[3] = low;
    gdt[4] = high;
}