/**
 * @file idt.h
 * @brief Defines the Interrupt Descriptor Table (IDT) interface for x86-64.
 *
 * @details Declares the IDT gate descriptor and IDTR structures,
 *          configuration constants, and functions for initializing,
 *          configuring, and loading the Interrupt Descriptor Table.
 *
 *          Provides the interface for registering interrupt and
 *          exception handlers, including support for configuring
 *          Interrupt Stack Table (IST) indices.
 *
 * @author ridham
 * @date 2026-10-30
 *
 * @note Intended for the x86-64 architecture.
 *
 * @note The IDT supports 256 interrupt vectors, with each gate
 *       descriptor occupying 16 bytes.
 *
 * @bug No known bugs.
 */


#pragma once

#include <stdint.h>

/**
 * @brief Number of entries in the Interrupt Descriptor Table.
 *
 * The x86-64 architecture supports 256 interrupt vectors,
 * numbered from 0 to 255.
 */
#define IDT_ENTRIES 256

/**
 * @brief Represents a 64-bit Interrupt Descriptor Table gate.
 *
 * @details Each gate describes an interrupt or exception handler,
 *          including its address, code segment selector, privilege
 *          attributes, and optional Interrupt Stack Table index.
 *
 *          The 64-bit handler address is divided into three separate
 *          offset fields.
 *
 * @note Each IDT entry occupies exactly 16 bytes.
 */
struct idt_entry {
    uint16_t offset_low;    /**< Bits 0-15 of the handler address. */
    uint16_t selector;      /**< GDT code segment selector. */
    uint8_t ist;            /**< Interrupt Stack Table index (bits 0-2). */
    uint8_t attributes;     /**< Gate type, privilege level, and present flag. */
    uint16_t offset_middle; /**< Bits 16-31 of the handler address. */
    uint32_t offset_high;   /**< Bits 32-63 of the handler address. */
    uint32_t reserved;      /**< Reserved field; must be zero. */
} __attribute__((packed));

/**
 * @brief Represents the Interrupt Descriptor Table Register (IDTR).
 *
 * @details Contains the size and linear base address of the IDT.
 *          This structure is passed to the LIDT instruction to
 *          install the Interrupt Descriptor Table into the CPU.
 *
 * @note Must be packed to ensure the structure is exactly 10 bytes
 *       in 64-bit mode, as required by the LIDT instruction.
 */
struct idtr {
    uint16_t limit; /**< Size of the IDT in bytes minus one. */
    uint64_t base;  /**< 64-bit linear address of the IDT. */
} __attribute__((packed));

/**
 * @brief Configures an individual Interrupt Descriptor Table entry.
 *
 * @details Constructs an IDT gate descriptor using the supplied
 *          handler address, code segment selector, gate attributes,
 *          and Interrupt Stack Table index.
 *
 * @param vector     Interrupt vector number (0-255).
 * @param handler    Address of the interrupt or exception handler.
 * @param selector   GDT code segment selector used by the handler.
 * @param attributes Gate attributes specifying the gate type,
 *                   privilege level, and present flag.
 * @param ist        Interrupt Stack Table index (0-7).
 *
 * @note The IST index occupies only the lower three bits of the field.
 */
void idt_set_entry(
    uint8_t vector,
    void (*handler)(void),
    uint16_t selector,
    uint8_t attributes,
    uint8_t ist
);

/**
 * @brief Initializes and loads the Interrupt Descriptor Table.
 *
 * @details Clears all 256 IDT entries, installs the available
 *          exception handlers (vectors 0-31), prepares the IDTR
 *          descriptor, and loads the IDT using the LIDT instruction.
 *
 *          Exception handlers are configured as present,
 *          Ring 0 interrupt gates.
 *
 * @note Exception vector 8 (Double Fault) is configured to use
 *       Interrupt Stack Table entry 1.
 *
 * @warning The IDT must be initialized before enabling interrupts
 *          or relying on CPU exception handling.
 */
void idt_init(void);
