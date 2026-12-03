#include "pic.h"
#include <stdint.h>
#include <kernel/arch/x86_64/io/io.h>

#define PIC_MASTER_CMD_PORT     0x20
#define PIC_MASTER_DATA_PORT    0x21
#define PIC_SLAVE_CMD_PORT      0xA0
#define PIC_SLAVE_DATA_PORT     0xA1

#define PIC_MASTER_VECTOR_OFFSET 0x20
#define PIC_SLAVE_VECTOR_OFFSET  0x28

#define PIC_EOI_CMD        0x20

#define PIC_ICW1_INIT       0x10
#define PIC_ICW1_ICW4       0x01

#define PIC_ICW4_8086       0x01

#define PIC_MASTER_CASCADE  0x04
#define PIC_SLAVE_ID        0x02


static void pic_write_command(uint16_t port, unsigned char value) {
    outb(port, value);
}

static void pic_write_data(uint16_t port, unsigned char value) {
    outb(port, value);
}

void pic_set_mask(unsigned char irq) {
    if (irq > 15) return;
    if (irq < 8) {
        uint8_t master_mask = inb(PIC_MASTER_DATA_PORT);
        master_mask |= (1 << irq);
        pic_write_data(PIC_MASTER_DATA_PORT, master_mask);
    }
    else {
        uint8_t slave_mask  = inb(PIC_SLAVE_DATA_PORT);
        slave_mask |= (1 << (irq - 8));
        pic_write_data(PIC_SLAVE_DATA_PORT,  slave_mask);
    }
}

void pic_clear_mask(unsigned char irq) {
    if (irq > 15) return;
    if (irq < 8) {
        uint8_t master_mask = inb(PIC_MASTER_DATA_PORT);
        master_mask &= ~(1 << irq);
        pic_write_data(PIC_MASTER_DATA_PORT, master_mask);
    }
    else {
        uint8_t slave_mask  = inb(PIC_SLAVE_DATA_PORT);
        slave_mask &= ~(1 << (irq - 8));
        pic_write_data(PIC_SLAVE_DATA_PORT,  slave_mask);
        pic_clear_mask(2);
    }
}

void pic_send_eoi(unsigned char irq) {
    if (irq > 15) return;
    if (irq >= 8 && irq <= 15) {
        pic_write_command(PIC_SLAVE_CMD_PORT, PIC_EOI_CMD);
    }

    pic_write_command(PIC_MASTER_CMD_PORT, PIC_EOI_CMD);
}


void pic_init(void) {
    // Begin initialization
    pic_write_command(PIC_MASTER_CMD_PORT, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    pic_write_command(PIC_SLAVE_CMD_PORT,  PIC_ICW1_INIT | PIC_ICW1_ICW4);

    // Set vector offsets.
    pic_write_data(PIC_MASTER_DATA_PORT, PIC_MASTER_VECTOR_OFFSET);
    pic_write_data(PIC_SLAVE_DATA_PORT,  PIC_SLAVE_VECTOR_OFFSET);

    // Configure cascade wiring.
    pic_write_data(PIC_MASTER_DATA_PORT, PIC_MASTER_CASCADE);
    pic_write_data(PIC_SLAVE_DATA_PORT,  PIC_SLAVE_ID);

    // Select 8086 mode.
    pic_write_data(PIC_MASTER_DATA_PORT, PIC_ICW4_8086);
    pic_write_data(PIC_SLAVE_DATA_PORT,  PIC_ICW4_8086);

    // Initialize both PICs with every IRQ masked
    pic_write_data(PIC_MASTER_DATA_PORT, 0xFF);
    pic_write_data(PIC_SLAVE_DATA_PORT,  0xFF);
}

void lapic_disable(void)
{
    uint32_t lo, hi;
    asm volatile ("rdmsr" : "=a"(lo), "=d"(hi) : "c"(0x1B));
    lo &= ~((1u << 11) | (1u << 10));   // APIC enable and x2APIC bits
    asm volatile ("wrmsr" :: "a"(lo), "d"(hi), "c"(0x1B));
}