#pragma once
#include "interrupt_frame.h"

/**
 * @brief Dispatches a CPU exception.
 *
 * Called by the common assembly interrupt handler.
 *
 * @param frame Pointer to the saved interrupt state.
 */
void exception_dispatcher(struct interrupt_frame *frame);