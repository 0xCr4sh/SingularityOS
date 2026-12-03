#pragma once

#include "interrupt_frame.h"

void exception_dispatcher(struct interrupt_frame *frame);