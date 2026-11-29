#pragma once

#include <stdint.h>

#define IDT_ENTRIES 256

/**
 * @brief Represents a 64-bit IDT gate descriptor.
 *
 * Each descriptor identifies an interrupt or exception handler.
 */
struct idt_entry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t attributes;
    uint16_t offset_middle;
    uint32_t offset_high;
    uint32_t reserved;
} __attribute__((packed));

/**
 * @brief Describes the location and size of the IDT.
 *
 * Used by the LIDT instruction.
 */
struct idtr {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

/**
 * @brief Sets an entry in the Interrupt Descriptor Table.
 *
 * Configures an IDT gate to point to the specified interrupt
 * or exception handler.
 *
 * @param vector     Interrupt vector number (0-255).
 * @param handler    Address of the handler function.
 * @param selector   Code segment selector used by the handler.
 * @param attributes Gate attributes (type, privilege level, present).
 * @param ist        Interrupt Stack Table index (0-7).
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
 * Initially clears all entries and loads the IDT into the CPU.
 */
void idt_init(void);