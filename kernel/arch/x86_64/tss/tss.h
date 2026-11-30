
/**
 * @file tss.h
 * @brief Defines the Task State Segment (TSS) interface for x86-64.
 *
 * @details Declares the 64-bit TSS structure and provides functions
 *          for initializing and inspecting the CPU's Task Register.
 *
 *          The TSS provides stack pointers for privilege-level
 *          transitions and Interrupt Stack Table (IST) entries
 *          for selecting dedicated interrupt stacks.
 *
 * @author ridham
 * @date 2026-11-02
 *
 * @note Intended for the x86-64 architecture.
 *
 * @note The TSS descriptor is installed in the GDT and activated
 *       using the LTR instruction.
 *
 * @bug No known bugs.
 */

#pragma once

#include <stdint.h>

/**
 * @brief Represents the 64-bit Task State Segment.
 *
 * @details Stores stack pointers used by the processor during
 *          privilege-level transitions and interrupt handling.
 *
 *          The processor uses RSP0-RSP2 when switching privilege
 *          levels and IST1-IST7 when an IDT gate specifies an
 *          Interrupt Stack Table entry.
 *
 *          The reserved fields must remain present to preserve
 *          the architectural layout expected by the processor.
 *
 * @note This structure must be packed and exactly 104 bytes
 *       in size.
 */
struct tss {
    uint32_t reserved0; /**< Reserved field; must be zero. */

    /** @name Privilege-level stack pointers
     *  Used when switching to a different privilege level.
     *  @{
     */
    uint64_t rsp0; /**< Stack pointer for Ring 0. */
    uint64_t rsp1; /**< Stack pointer for Ring 1. */
    uint64_t rsp2; /**< Stack pointer for Ring 2. */
    /** @} */

    uint64_t reserved1; /**< Reserved field; must be zero. */

    /** @name Interrupt Stack Table
     *  Dedicated stack pointers selectable through IDT gates.
     *  @{
     */
    uint64_t ist1; /**< Stack pointer for IST entry 1. */
    uint64_t ist2; /**< Stack pointer for IST entry 2. */
    uint64_t ist3; /**< Stack pointer for IST entry 3. */
    uint64_t ist4; /**< Stack pointer for IST entry 4. */
    uint64_t ist5; /**< Stack pointer for IST entry 5. */
    uint64_t ist6; /**< Stack pointer for IST entry 6. */
    uint64_t ist7; /**< Stack pointer for IST entry 7. */
    /** @} */

    uint64_t reserved2; /**< Reserved field; must be zero. */

    uint16_t reserved3; /**< Reserved field; must be zero. */
    uint16_t iomap_base; /**< Offset of the I/O permission bitmap. */
} __attribute__((packed));

/**
 * @brief Verifies the architectural size of the TSS structure.
 *
 * A 64-bit TSS must occupy exactly 104 bytes.
 */
_Static_assert(sizeof(struct tss) == 104, "Invalid TSS structure size");

/**
 * @brief Initializes and activates the kernel's Task State Segment.
 *
 * @details Prepares the kernel privilege-level stack and dedicated
 *          Double Fault IST stack, configures the TSS, installs its
 *          descriptor into the GDT, and loads the Task Register
 *          using the LTR instruction.
 *
 * @note The GDT must be initialized before calling this function.
 *
 * @note The TSS descriptor must be available at GDT_TSS_SELECTOR.
 */
void tss_init(void);

/**
 * @brief Reads the currently loaded Task Register selector.
 *
 * @details Uses the STR instruction to retrieve the selector
 *          currently stored in the CPU's Task Register.
 *
 * @return Current Task Register selector.
 */
uint16_t tss_get_selector(void);
