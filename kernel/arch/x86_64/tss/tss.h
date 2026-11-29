#pragma once

#include <stdint.h>

/**
 * @brief Represents the 64-bit Task State Segment.
 *
 * Used by the processor for privilege-level stack switching
 * and Interrupt Stack Table (IST) selection.
 */
struct tss {
    uint32_t reserved0;

    uint64_t rsp0;
    uint64_t rsp1;
    uint64_t rsp2;

    uint64_t reserved1;

    uint64_t ist1;
    uint64_t ist2;
    uint64_t ist3;
    uint64_t ist4;
    uint64_t ist5;
    uint64_t ist6;
    uint64_t ist7;

    uint64_t reserved2;

    uint16_t reserved3;
    uint16_t iomap_base;
} __attribute__((packed));

_Static_assert(sizeof(struct tss) == 104, "Invalid TSS structure size");

/**
 * @brief Initializes the Task State Segment.
 */
void tss_init(void);

/**
 * @brief Reads the current Task Register selector.
 *
 * @return Current Task Register selector.
 */
uint16_t tss_get_selector(void);