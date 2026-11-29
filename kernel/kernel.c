#include <boot/boot.h>
#include <kernel/serial/serial.h>
#include <kernel/framebuffer/framebuffer.h>
#include <kernel/text/console.h>
#include <kernel/cpu/cpu.h>
#include <kernel/arch/x86_64/idt/idt.h>
#include <kernel/arch/x86_64/gdt/gdt.h>
#include <kernel/arch/x86_64/tss/tss.h>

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
    
    console_printf("Starting SingularityOS...\n");

    halt:
    for (;;) {
        __asm__ volatile ("hlt");
    }
}