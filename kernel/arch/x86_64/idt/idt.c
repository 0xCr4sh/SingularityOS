/**
 * @file idt.c
 * @brief Implements Interrupt Descriptor Table management for x86-64.
 *
 * @details Provides functionality for constructing, configuring,
 *          and loading the Interrupt Descriptor Table (IDT).
 *
 *          Initializes all 256 IDT entries, registers the available
 *          CPU exception handlers (vectors 0-31), and prepares the
 *          IDTR descriptor for loading through the LIDT instruction.
 *
 *          Also configures the Double Fault exception to use a
 *          dedicated Interrupt Stack Table (IST) entry.
 *
 * @author ridham
 * @date 2026-10-30
 *
 * @note Exception handler stubs are provided by the architecture-
 *       specific assembly implementation.
 *
 * @note The IDT is loaded using the LIDT instruction.
 *
 * @bug No known bugs.
 */


#include "idt.h"
#include <kernel/arch/x86_64/gdt/gdt.h>

static struct idt_entry idt[IDT_ENTRIES];
static struct idtr idtr;

#define ISR_LIST(X) \
    X(0)            \
    X(1)            \
    X(2)            \
    X(3)            \
    X(4)            \
    X(5)            \
    X(6)            \
    X(7)            \
    X(8)            \
    X(9)            \
    X(10)           \
    X(11)           \
    X(12)           \
    X(13)           \
    X(14)           \
    X(15)           \
    X(16)           \
    X(17)           \
    X(18)           \
    X(19)           \
    X(20)           \
    X(21)           \
    X(22)           \
    X(23)           \
    X(24)           \
    X(25)           \
    X(26)           \
    X(27)           \
    X(28)           \
    X(29)           \
    X(30)           \
    X(31)           \
    X(32)           \
    X(33)           \
    X(34)           \
    X(35)           \
    X(36)           \
    X(37)           \
    X(38)           \
    X(39)           \
    X(40)           \
    X(41)           \
    X(42)           \
    X(43)           \
    X(44)           \
    X(45)           \
    X(46)           \
    X(47)

#define DECLARE_ISR(vector) extern void isr##vector(void);

ISR_LIST(DECLARE_ISR)

#undef DECLARE_ISR

#define ISR_POINTER(vector) isr##vector,

static void (*interrupt_stubs[48])(void) = {
    ISR_LIST(ISR_POINTER)
};

#undef ISR_POINTER

#undef ISR_LIST


/**
 * @brief Loads the IDT register with the provided descriptor.
 *
 * @param descriptor Pointer to the IDTR descriptor.
 */
static void idt_load(const struct idtr *descriptor)
{
    if (!descriptor) return;

    // lidt [address]
    __asm__ volatile(
        "lidt %0"
        :
        : "m"(*descriptor)
        : "memory"
    );
}


/**
 * @brief Initializes and loads the Interrupt Descriptor Table.
 *
 * Initially clears all entries and loads the IDT into the CPU.
 */
void idt_init(void)
{
    for (int i = 0; i < IDT_ENTRIES; i++)
    {
        idt[i] = (struct idt_entry){0};
    }

    for (uint8_t i = 0; i < 48; i++)
    {
        uint8_t ist = (i == 8) ? 1 : 0;
        idt_set_entry(i, interrupt_stubs[i], GDT_KERNEL_CODE_SELECTOR, 0x8E, ist);
    }

    idtr.limit = (sizeof(struct idt_entry) * 256) - 1;
    idtr.base  = (uint64_t)idt;

    idt_load(&idtr);
}


/**
 * @brief Configures an individual IDT entry.
 *
 * Splits the 64-bit handler address into the three offset fields
 * required by the x86-64 IDT gate descriptor.
 *
 * @param vector     Interrupt vector number (0-255).
 * @param handler    Address of the handler function.
 * @param selector   Code segment selector.
 * @param attributes Gate attributes.
 * @param ist        Interrupt Stack Table index    (0-7).
 */
void idt_set_entry(
    uint8_t vector,
    void (*handler)(void),
    uint16_t selector,
    uint8_t attributes,
    uint8_t ist
)
{
    if (!handler) return;

    uint64_t address = (uint64_t)handler;

    idt[vector].offset_low      =   address & 0xFFFF;
    idt[vector].selector        =   selector;
    idt[vector].ist             =   ist & 0x07;
    idt[vector].attributes      =   attributes;
    idt[vector].offset_middle   =   (address >> 16) & 0xFFFF;
    idt[vector].offset_high     =   (address >> 32) & 0xFFFFFFFF;
    idt[vector].reserved        =   0;
}