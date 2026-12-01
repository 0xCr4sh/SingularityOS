#pragma once

#include "rsdp.h"
#include "fadt.h"
#include "acpi_std_header.h"

#include <stddef.h>


/**
 * @brief Validates an ACPI checksum.
 *
 * @param data Pointer to the data.
 * @param length Number of bytes to include.
 * @return 1 if the checksum is valid, otherwise 0.
 */
int acpi_validate_checksum(const void* data, size_t length);


/**
 * @brief Validates an RSDP structure.
 *
 * @param rsdp Pointer to the structure.
 * @return 1 if valid, otherwise 0.
 */
int acpi_validate_rsdp(const struct rsdp* rsdp);



/**
 * @brief Converts physical address to HHDM virtual address.
 *
 * @param physical_address Physical address to convert.
 * @return Virtual HHDM address void pointer, otherwise nullptr if fails to retrieve hhdm offset.
 */
void* acpi_hhdm_phys_to_virt(uint64_t physical_address);


/**
 * @brief Retrieves RSDT virtual address.
 *
 * @param rsdp RSDP pointer.
 * @return RSDT virtual address.
 * 
 * @note Requires a valid virtual RSDP pointer.
 */
const struct acpi_sdt_header* acpi_get_rsdt(const struct rsdp* rsdp);

/**
 * @brief Retrieves the RSDP struct from the bootloader.
 *
 * @param rsdp Receives the retreived struct.
 *
 * @return 1 if retreival was successful.
 * @return 0 if retreival was unsuccessful.
 */
int acpi_get_rsdp(const struct rsdp** rsdp);

/**
 * @brief Validates a ACPI System Description Table header with the provided signature
 *
 * @param header Pointer to the ACPI SDT header.
 * @param expected_signature Signature to validate against.
 * 
 * @return 1 if header passed the validation.
 * @return 0 if header failed the validation.
 * 
 */
int acpi_validate_sdt(const struct acpi_sdt_header* header, const char expected_signature[4]);


/**
 * @brief Retrieves RSDT table entries.
 *
 * @param entries Receives the retreived entries.
 * 
 * @return Number of entries in provided RSDT.
 * 
 * @note Requires a valid virtual RSDT.
 */
size_t acpi_get_rsdt_entries(const uint32_t** entries, const struct acpi_sdt_header *rsdt);


/**
 * @brief Finds and returns the FADT from the RSDT.
 *
 * @param rsdt Validated RSDT header.
 * @return Pointer to the FADT, or NULL if not found or invalid.
 */
const struct acpi_fadt* acpi_get_fadt(const struct acpi_sdt_header* rsdt);


/**
 * @brief Checks whether an 8042 PS/2 controller is present.
 *
 * @param fadt Validated FADT.
 * @return 1 if present, otherwise 0.
 */
int acpi_has_8042_controller(const struct acpi_fadt* fadt);