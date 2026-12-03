#include "irq_dispatcher.h"
#include <kernel/driver/pic/pic.h>

static void (*handlers[16])(struct interrupt_frame*) = {0};


bool irq_register_handler(uint8_t irq, void (*handler)(struct interrupt_frame*)) {
    if (irq > 15 || !handler || handlers[irq]) return false;
    
    handlers[irq] = handler;
    
    return true;
}

bool irq_unregister_handler(uint8_t irq) {
    if (irq > 15 || !handlers[irq]) return false;

    handlers[irq] = nullptr;
    
    return true;
}

void irq_dispatcher(struct interrupt_frame *frame) {
    if (!frame || frame->vector < 32 || frame->vector > 47) return;

    uint8_t irq = frame->vector - 32;

    if (handlers[irq])
        handlers[irq](frame);

    pic_send_eoi(irq);
}