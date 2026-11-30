/**
 * @file tss.c
 * @brief Implements Task State Segment management for x86-64.
 *
 * @details Provides functionality for initializing and activating
 *          the kernel's Task State Segment (TSS).
 *
 *          Allocates dedicated kernel stacks for privilege-level
 *          transitions and Double Fault exception handling.
 *
 *          Configures RSP0 for Ring 0 stack switching and IST1
 *          for the Double Fault exception stack.
 *
 *          Installs the TSS descriptor into the Global Descriptor
 *          Table (GDT) and loads the Task Register using the
 *          architecture-specific LTR instruction.
 *
 *          Also provides functionality for inspecting the currently
 *          loaded Task Register selector.
 *
 * @author ridham
 * @date 2026-11-02
 *
 * @note The TSS descriptor occupies two consecutive GDT entries.
 *
 * @note The kernel and Double Fault stacks are statically allocated
 *       and aligned to 16 bytes.
 *
 * @warning The GDT must be initialized before the TSS is activated.
 *
 * @bug No known bugs.
 */

#include "tss.h"
#include <kernel/arch/x86_64/gdt/gdt.h>

#define TSS_STACK_SIZE (16 * 1024)


/**
 * @brief Kernel stack used during privilege-level transitions.
 */
static uint8_t kernel_stack[TSS_STACK_SIZE]
    __attribute__((aligned(16)));


/**
 * @brief Dedicated stack for Double Fault exceptions.
 */
static uint8_t double_fault_stack[TSS_STACK_SIZE]
    __attribute__((aligned(16)));


/**
 * @brief The kernel's Task State Segment.
 */
static struct tss kernel_tss;


/**
 * @brief Loads the Task Register with the TSS selector.
 *
 * @param selector GDT selector referencing the TSS descriptor.
 */
static void tss_load(uint16_t selector)
{
    // ltr [selector]
    __asm__ volatile (
        "ltr %0"
        :
        : "r"(selector)
        : "memory"
    );
}


/**
 * @brief Initializes the Task State Segment.
 */
void tss_init(void)
{
    kernel_tss.rsp0 = (uintptr_t)(kernel_stack + sizeof(kernel_stack));

    kernel_tss.ist1 = (uintptr_t)(double_fault_stack + sizeof(double_fault_stack));

    kernel_tss.iomap_base = sizeof(struct tss);

    gdt_set_tss((uintptr_t)&kernel_tss, sizeof(struct tss) - 1);

    tss_load(GDT_TSS_SELECTOR);
}

/**
 * @brief Reads the current Task Register selector.
 *
 * @return Current Task Register selector.
 */
uint16_t tss_get_selector(void)
{
    uint16_t selector;

    __asm__ volatile (
        "str %0"
        : "=r"(selector)
    );

    return selector;
}