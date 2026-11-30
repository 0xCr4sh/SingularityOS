/**
 * @file exception.c
 * @brief Implements CPU exception identification and dispatching.
 *
 * @details Provides functionality for identifying x86-64 CPU
 *          exceptions using their vector numbers and dispatching
 *          them to the exception reporting routine.
 *
 *          Includes human-readable names for the architecturally
 *          defined exception vectors (0-31).
 *
 *          When an exception occurs, the dispatcher reports the
 *          exception name, vector number, error code, instruction
 *          pointer, code segment, and processor flags.
 *
 *          Exception information is printed to both the framebuffer
 *          console and serial output for debugging purposes.
 *
 *          Since exception recovery is not yet implemented, the
 *          dispatcher disables interrupts and halts the CPU after
 *          reporting the exception.
 *
 * @author ridham
 * @date 2026-11-02
 *
 * @note Depends on the interrupt_frame structure supplied by the
 *       common assembly interrupt handler.
 *
 * @warning Exceptions are currently fatal and cannot be recovered.
 *
 * @bug No known bugs.
 */


#include "exception.h"
#include <kernel/defs.h>
#include <kernel/graphics/console/console.h>
#include <kernel/driver/serial/serial.h>


/**
 * @brief Returns the name of a CPU exception.
 *
 * @param vector Exception vector number.
 * @return Human-readable exception name.
 */
static const char *exception_name(uint64_t vector)
{
    switch (vector)
    {
        case 0:  return "Divide Error";
        case 1:  return "Debug";
        case 2:  return "Non-Maskable Interrupt";
        case 3:  return "Breakpoint";
        case 4:  return "Overflow";
        case 5:  return "Bound Range Exceeded";
        case 6:  return "Invalid Opcode";
        case 7:  return "Device Not Available";
        case 8:  return "Double Fault";
        case 9:  return "Coprocessor Segment Overrun (Reserved)";
        case 10: return "Invalid TSS";
        case 11: return "Segment Not Present";
        case 12: return "Stack-Segment Fault";
        case 13: return "General Protection Fault";
        case 14: return "Page Fault";
        case 15: return "Reserved";
        case 16: return "x87 Floating-Point Exception";
        case 17: return "Alignment Check";
        case 18: return "Machine Check";
        case 19: return "SIMD Floating-Point Exception";
        case 20: return "Virtualization Exception";
        case 21: return "Control Protection Exception";
        case 22: return "Reserved";
        case 23: return "Reserved";
        case 24: return "Reserved";
        case 25: return "Reserved";
        case 26: return "Reserved";
        case 27: return "Reserved";
        case 28: return "Hypervisor Injection Exception";
        case 29: return "VMM Communication Exception";
        case 30: return "Security Exception";
        case 31: return "Reserved";

        default: return "Unknown Exception";
    }
}


void exception_dispatcher(struct interrupt_frame *frame)
{
    if (frame == nullptr)
    {
        return;
    }


    console_clear();
    console_printf("\n");
    console_printf("================================\n");
    console_printf("       CPU EXCEPTION\n");
    console_printf("================================\n");

    console_printf("Exception:  %s\n", exception_name(frame->vector));
    console_printf("Vector:     %lld\n", frame->vector);
    console_printf("Error Code: %p\n", frame->error_code);
    console_printf("RIP:        %p\n", frame->rip);
    console_printf("CS:         %p\n", frame->cs);
    console_printf("RFLAGS:     %p\n", frame->rflags);

    console_printf("================================\n");


    serial_printf("\n");
    serial_printf("================================\n");
    serial_printf("       CPU EXCEPTION\n");
    serial_printf("================================\n");

    serial_printf("Exception:  %s\n", exception_name(frame->vector));
    serial_printf("Vector:     %lld\n", frame->vector);
    serial_printf("Error Code: %p\n", frame->error_code);
    serial_printf("RIP:        %p\n", frame->rip);
    serial_printf("CS:         %p\n", frame->cs);
    serial_printf("RFLAGS:     %p\n", frame->rflags);

    serial_printf("================================\n");

    /*
     * For now, we don't have exception recovery.
     * Halt the CPU instead of continuing execution.
     */
    for (;;)
        __asm__ volatile ("cli; hlt");
}