#pragma once

#include <stdint.h>


/**
 * @brief Extended ACPI Root System Description Pointer.
 *
 * @details Used by ACPI 2.0 and later.
 */
struct rsdp {
    char signature[8];
    uint8_t checksum;
    char oem_id[6];
    uint8_t revision;
    uint32_t rsdt_address;

    // ACPI 2.0+ fields
    uint32_t length;
    uint64_t xsdt_address;
    uint8_t extended_checksum;
    uint8_t reserved[3];
} __attribute__((packed));