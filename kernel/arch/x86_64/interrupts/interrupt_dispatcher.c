/**
 * @file interrupt_dispatcher.c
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


#include "interrupt_dispatcher.h"
#include <kernel/defs.h>
#include <kernel/graphics/console/console.h>
#include <kernel/driver/serial/serial.h>
#include "exception_dispatcher.h"
#include "irq_dispatcher.h"

void interrupt_dispatcher(struct interrupt_frame *frame)
{
    if (frame == nullptr)
        return;

    if (frame->vector <= 31)
        exception_dispatcher(frame);

    if (frame->vector >= 32 && frame->vector <= 47)
        irq_dispatcher(frame);
}