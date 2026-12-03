#pragma once

#include "interrupt_frame.h"
#include <kernel/defs.h>



bool irq_register_handler(uint8_t irq, void (*handler)(struct interrupt_frame*));

bool irq_unregister_handler(uint8_t irq);

void irq_dispatcher(struct interrupt_frame *frame);