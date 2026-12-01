#pragma once

#include "acpi_std_header.h"

/**
 * @brief Fixed ACPI Description Table (FADT).
 *
 * Contains information about fixed ACPI hardware features.
 */
struct acpi_fadt {
    struct acpi_sdt_header header;

    // Bytes between the SDT header and IA_PC_BOOT_ARCH.
    uint8_t reserved[73];

    /**
     * @brief IA-PC Boot Architecture Flags.
     */
    uint16_t ia_pc_boot_arch;
} __attribute__((packed));


#define ACPI_BOOT_ARCH_8042 (1 << 1)