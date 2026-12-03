/**
 * @file kernel.c
 * @brief Implements the kernel entry point and system initialization sequence.
 *
 * @details Provides the kernel_main() entry point, responsible for
 *          initializing the fundamental subsystems required by Singularity.
 *
 *          The initialization sequence includes:
 *
 *          - CPU initialization and feature configuration.
 *          - Serial driver initialization for debugging and diagnostics.
 *          - Boot information retrieval from the bootloader.
 *          - Framebuffer configuration and injection.
 *          - Kernel console initialization.
 *          - Global Descriptor Table (GDT) initialization.
 *          - Task State Segment (TSS) initialization.
 *          - Interrupt Descriptor Table (IDT) initialization.
 *
 *          If a critical initialization step fails, the kernel reports
 *          the failure through the serial interface and enters a halted
 *          state to prevent further execution.
 *
 *          After successful initialization, the kernel prints its
 *          startup message and enters the halt loop.
 *
 * @author ridham
 * @date 2026-10-26
 *
 * @note This file coordinates subsystem initialization but delegates
 *       individual initialization procedures to their respective modules.
 *
 * @warning The kernel must not proceed when critical subsystem
 *          initialization fails.
 *
 * @bug No known bugs.
 */

#include <boot/boot.h>
#include <kernel/driver/serial/serial.h>
#include <kernel/graphics/framebuffer/framebuffer.h>
#include <kernel/graphics/console/console.h>
#include <kernel/cpu/cpu.h>
#include <kernel/arch/x86_64/idt/idt.h>
#include <kernel/arch/x86_64/gdt/gdt.h>
#include <kernel/arch/x86_64/tss/tss.h>
#include <kernel/driver/input/ps2/ps2_controller.h>
#include <kernel/driver/input/ps2/ps2_keyboard.h>
#include <kernel/driver/pic/pic.h>
#include <kernel/firmware/acpi/acpi.h>
#include <kernel/arch/x86_64/io/io.h>
#include <kernel/arch/x86_64/interrupts/interrupts.h>

/**
 * @brief Kernel entry point.
 *
 * Initializes the CPU, debugging facilities, boot information,
 * framebuffer, console, and essential x86-64 descriptor tables.
 *
 * If any required initialization step fails, the failure is reported
 * through the serial interface before the processor enters a halted
 * state.
 *
 * On successful initialization, prints the kernel startup message
 * and enters an infinite halt loop.
 *
 * @note This function does not return.
 */

 static void lapic_disable(void)
{
    uint32_t lo, hi;
    asm volatile ("rdmsr" : "=a"(lo), "=d"(hi) : "c"(0x1B));
    lo &= ~((1u << 11) | (1u << 10));   // APIC enable and x2APIC bits
    asm volatile ("wrmsr" :: "a"(lo), "d"(hi), "c"(0x1B));
}

void kernel_main(void)
{
    cpu_init();

    serial_init();

    struct boot_info boot;

    int boot_init_status = init_boot_info(&boot);
    if (!boot_init_status)
    {   
        serial_printf("init_boot_info failed. ReturnVal = %d\n", boot_init_status);
        goto halt;
    }

    framebuffer_inject(&boot.framebuffer);  
    
    int console_init_status = console_init(&boot);
    if (!console_init_status)
    {
        serial_printf("console_init failed. ReturnVal = %d\n", console_init_status);
        goto halt;
    }

    asm volatile ("cli");
    
    /* CPU structures */
    gdt_init();
    tss_init();
    
    /* Interrupt infrastructure */
    idt_init();
    lapic_disable();

    pic_init();
    
    /* Hardware */

    if (ps2_controller_init()) {
        /* Keyboard */
        if (ps2_keyboard_init()) {
            /* Enable keyboard interrupt at the controller */
            if (ps2_enable_first_port_irq()) {
                /* Allow keyboard IRQ through the PIC */
                pic_clear_mask(1);
            }
            else {
                console_printf("pic driver failure: pic_clear_mask failed.\n");
                serial_printf("pic driver failure: pic_clear_mask failed.\n");
            }
        }
        else {
            console_printf("ps2 keyboard driver failure: ps2_keyboard_init failed.\n");
            serial_printf("ps2 keyboard driver failure: ps2_keyboard_init failed.\n");
        }
    }
    else
    {
        console_printf("ps2 controller driver failure: ps2_controller_init failed.\n");
        serial_printf("ps2 controller driver failure: ps2_controller_init failed.\n");
    }

    ps2_flush_output_buffer();   // a stale byte can block further IRQ1s
    serial_printf("PIC mask=0x%x\n", inb(0x21));
    asm volatile ("sti");

    
    console_printf("Booting SingularityOS.\n");

    struct keyboard_state state = {0};
    struct ps2_scancode_decoder decoder = {0};

    while (1) {
        keyboard_begin_frame(&state);
        ps2_keyboard_process_input(&decoder, &state);
        
        if (keyboard_is_key_down(&state, KEY_W)) {
            console_printf("w");
        }

        // Other kernel work...
    }

    halt:
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
