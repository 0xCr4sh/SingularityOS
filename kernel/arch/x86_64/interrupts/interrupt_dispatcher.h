
/**
 * @file interrupt_dispatcher.h
 * @brief Declares the CPU exception handling interface for x86-64.
 *
 * @details Provides the interface for dispatching CPU exceptions
 *          received through the Interrupt Descriptor Table (IDT).
 *
 *          The exception dispatcher receives the saved interrupt
 *          frame and processes the exception based on its vector.
 *
 * @author ridham
 * @date 2026-11-02
 *
 * @note Intended for the x86-64 architecture.
 *
 * @note Requires the interrupt_frame structure defined in
 *       interrupt_frame.h.
 *
 * @bug No known bugs.
 */

#pragma once

#include "interrupt_frame.h"

/**
 * @brief Dispatches a CPU interrupt to the appropriate handler.
 *
 * @details Called by the common assembly interrupt handler when
 *          a CPU exception occurs.
 *
 *          Identifies the interrupt using its vector number and
 *          reports the saved CPU state, including the interrupt
 *          name, error code, instruction pointer, code segment,
 *          and processor flags.
 *
 *          Currently, exception recovery is not implemented.
 *          The dispatcher halts the CPU after reporting the
 *          exception.
 *
 * @param frame Pointer to the saved interrupt state.
 *
 * @note A null frame pointer is safely ignored.
 *
 * @warning This implementation does not support exception recovery.
 */
void interrupt_dispatcher(struct interrupt_frame *frame);
