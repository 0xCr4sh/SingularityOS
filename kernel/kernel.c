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

    gdt_init();
    tss_init();
    idt_init();

    if (!ps2_controller_init())
    {
        console_printf("ps2 controller driver failure: ps2_controller_init failed.\n");
        serial_printf("ps2 controller driver failure: ps2_controller_init failed.\n");
        goto halt;
    }

    if (!ps2_keyboard_init())
    {
        console_printf("ps2 keyboard driver failure: ps2_keyboard_init failed.\n");
        serial_printf("ps2 keyboard driver failure: ps2_keyboard_init failed.\n");
    }

    console_printf("Booting SingularityOS.\n");


    struct ps2_scancode_decoder decoder = {0};
    struct keyboard_state keyboard = {0};

    while (true) {
        keyboard_begin_frame(&keyboard);


        uint8_t scancode;

        if (!ps2_keyboard_poll(&scancode))
            continue;

        struct ps2_key_event event;

        if (!ps2_scancode_decode(&decoder, scancode, &event))
            continue;

        ps2_keyboard_process_event(&keyboard, &event);

        if (keyboard_is_key_down(&keyboard, KEY_W)) {
            console_printf("w");
        }
    }


    halt:
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
