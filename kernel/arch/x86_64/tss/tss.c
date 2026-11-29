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