#pragma once

#define PIC_VECTOR_IRQ0    0x20
#define PIC_VECTOR_IRQ1    0x21
#define PIC_VECTOR_IRQ2    0x22
#define PIC_VECTOR_IRQ3    0x23
#define PIC_VECTOR_IRQ4    0x24
#define PIC_VECTOR_IRQ5    0x25
#define PIC_VECTOR_IRQ6    0x26
#define PIC_VECTOR_IRQ7    0x27
#define PIC_VECTOR_IRQ8    0x28
#define PIC_VECTOR_IRQ9    0x29
#define PIC_VECTOR_IRQ10   0x2a
#define PIC_VECTOR_IRQ11   0x2b
#define PIC_VECTOR_IRQ12   0x2c
#define PIC_VECTOR_IRQ13   0x2d
#define PIC_VECTOR_IRQ14   0x2e
#define PIC_VECTOR_IRQ15   0x2f

#define PIC_IRQ_KEYBOARD    0x01
#define PIC_VECTOR_KEYBOARD 0x21

void pic_init(void);

void pic_set_mask(unsigned char irq);

void pic_clear_mask(unsigned char irq);

void pic_send_eoi(unsigned char irq);

void lapic_disable(void);