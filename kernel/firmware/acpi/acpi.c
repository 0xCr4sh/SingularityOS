#include "acpi.h"
#include <kernel/lib/memory/memory.h>
#include <boot/boot.h>

int acpi_validate_checksum(const void* data, size_t length)
{
    const uint8_t* bytes = data;
    uint8_t sum = 0;

    for (size_t i = 0; i < length; i++) {
        sum += bytes[i];
    }

    return sum == 0;
}

int acpi_validate_rsdp(const struct rsdp* rsdp)
{
    if (!rsdp)
        return 0;

    if (memcmp(rsdp->signature, "RSD PTR ", 8) != 0)
        return 0;

    if (!acpi_validate_checksum(rsdp, 20))
        return 0;


    // ACPI 1.0 doesn't have extended fields.
    if (rsdp->revision == 0)
        return 1;

    // ACPI 2.0+
    if (rsdp->length < sizeof(struct rsdp))
        return 0;

    if (!acpi_validate_checksum(rsdp, rsdp->length))
        return 0;

    return 1;
}


void* acpi_hhdm_phys_to_virt(uint64_t physical_address)
{
    uint64_t hhdm_offset = 0;

    if (!get_hhdm_offset(&hhdm_offset))
        return NULL;

    return (void*)(uintptr_t)(physical_address + hhdm_offset);
}


const struct acpi_sdt_header* acpi_get_rsdt(const struct rsdp* rsdp)
{
    uint32_t rsdt_phys = rsdp->rsdt_address;

    return acpi_hhdm_phys_to_virt((uint64_t)rsdt_phys);
}


int acpi_validate_sdt(const struct acpi_sdt_header* header, const char expected_signature[4])
{
    if (!header)
        return 0;

    if (memcmp(header->signature, expected_signature, 4) != 0)
        return 0;

    if (header->length < sizeof(struct acpi_sdt_header))
        return 0;

    if (!acpi_validate_checksum(header, header->length))
        return 0;

    return 1;
}


size_t acpi_get_rsdt_entries(const uint32_t** entries, const struct acpi_sdt_header *rsdt)
{
    *entries = (const uint32_t*)((const uint8_t*)rsdt + sizeof(struct acpi_sdt_header));

    return (rsdt->length - sizeof(struct acpi_sdt_header)) / 4;
}

const struct acpi_fadt* acpi_get_fadt(const struct acpi_sdt_header* rsdt)
{
    if (!rsdt)
        return NULL;

    if (!acpi_validate_sdt(rsdt, "RSDT"))
        return NULL;

    const uint32_t* entries = NULL;
    size_t count = acpi_get_rsdt_entries(&entries, rsdt);

    if (!entries)
        return NULL;


    for (size_t i = 0; i < count; i++) {
        if (entries[i] == 0)
            continue;

        const struct acpi_sdt_header* table = acpi_hhdm_phys_to_virt(entries[i]);

        if (!table)
            continue;

        if (!acpi_validate_sdt(table, "FACP"))
            continue;

        if (table->length < offsetof(struct acpi_fadt, ia_pc_boot_arch) + sizeof(uint16_t))
            continue;

        return (const struct acpi_fadt*)table;
    }

    return NULL;
}


/**
 * @brief Checks whether an 8042 PS/2 controller is present.
 *
 * @param fadt Validated FADT.
 * @return 1 if present, otherwise 0.
 */
int acpi_has_8042_controller(const struct acpi_fadt* fadt) {
    if (!fadt)
        return 0;

    return (fadt->ia_pc_boot_arch & ACPI_BOOT_ARCH_8042) != 0;
}

int acpi_get_rsdp(const struct rsdp** rsdp)
{
    return get_rsdp(rsdp);
}