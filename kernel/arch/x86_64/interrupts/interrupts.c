#include "interrupts.h"

uint64_t irq_save(void) {
    uint64_t flags;

    asm volatile (
        "pushfq\n"
        "pop %0\n"
        "cli"
        : "=r"(flags)
        :
        : "memory"
    );

    return flags;
}

void irq_restore(uint64_t flags) {
    if (flags & (1ULL << 9))
        asm volatile ("sti" ::: "memory");
    else
        asm volatile ("cli" ::: "memory");
}