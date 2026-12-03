#include "ps2_controller.h"
#include <kernel/arch/x86_64/io/io.h>
#include <kernel/firmware/acpi/acpi.h>
#include <stddef.h>

#define PS2_DATA_PORT                       0x60
#define PS2_STATUS_PORT                     0x64
#define PS2_CMD_PORT                        0x64

#define PS2_CMD_READ_CONFIG                 0x20
#define PS2_CMD_WRITE_CONFIG                0x60

#define PS2_CMD_SELF_TEST                   0xAA
#define PS2_CMD_SELF_TEST_RESPONSE          0x55

#define PS2_CMD_TEST_FIRST_PORT             0xAB
#define PS2_CMD_TEST_FIRST_PORT_RESPONSE    0x00
#define PS2_CMD_TEST_SECOND_PORT            0xA9
#define PS2_CMD_TEST_SECOND_PORT_RESPONSE   0x00

#define PS2_CMD_ENABLE_FIRST                0xAE
#define PS2_CMD_ENABLE_SECOND               0xA8

#define PS2_CMD_DISABLE_FIRST               0xAD
#define PS2_CMD_DISABLE_SECOND              0xA7

#define PS2_CONFIG_FIRST_IRQ                (1u << 0)
#define PS2_CONFIG_SECOND_IRQ               (1u << 1)
#define PS2_CONFIG_FIRST_CLOCK              (1u << 4)
#define PS2_CONFIG_SECOND_CLOCK             (1u << 5)
#define PS2_CONFIG_TRANSLATION              (1u << 6)

#define PS2_STATUS_OUTPUT_BUFFER_FULL       (1u << 0)
#define PS2_STATUS_INPUT_BUFFER_FULL        (1u << 1)

#define PS2_TIMEOUT_ITERATIONS              10000u


static struct ps2_controller controller = {0};


uint8_t ps2_read_status(void) {
    return inb(PS2_STATUS_PORT);
}

uint8_t ps2_read_data(void) {
    return inb(PS2_DATA_PORT);
}

void ps2_write_command(uint8_t command) {
    outb(PS2_CMD_PORT, command);
}

void ps2_write_data(uint8_t data) {
    outb(PS2_DATA_PORT, data);
}


bool ps2_wait_input_buffer(void) {

    if (!(inb(PS2_STATUS_PORT) & PS2_STATUS_INPUT_BUFFER_FULL)) return true;

    for (size_t i = 0; i < PS2_TIMEOUT_ITERATIONS; i++) {
        if (!(inb(PS2_STATUS_PORT) & PS2_STATUS_INPUT_BUFFER_FULL)) return true;
    }

    return false;
}

bool ps2_wait_output_buffer(void) {

    if (inb(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_BUFFER_FULL) return true;

    for (size_t i = 0; i < PS2_TIMEOUT_ITERATIONS; i++) {
        if (inb(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_BUFFER_FULL) return true;
    }

    return false;
}

bool ps2_disable_ports(void) {
    return ps2_disable_first_port() && ps2_disable_second_port();
}

bool ps2_disable_first_port(void) {
    if (!ps2_wait_input_buffer()) return false;
    
    outb(PS2_CMD_PORT, PS2_CMD_DISABLE_FIRST);

    return true;
}

bool ps2_disable_second_port(void) {
    if (!ps2_wait_input_buffer()) return false;

    outb(PS2_CMD_PORT, PS2_CMD_DISABLE_SECOND);

    return true;
}

bool ps2_flush_output_buffer(void) {
    for (size_t i = 0; i < PS2_TIMEOUT_ITERATIONS; i++) {
        if (!(inb(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_BUFFER_FULL))
            return true;

        inb(PS2_DATA_PORT);
    }

    return false;
}

bool ps2_read_config(uint8_t *config) {
    if (!config) return false;

    if (!ps2_wait_input_buffer()) return false;
    outb(PS2_CMD_PORT, PS2_CMD_READ_CONFIG);

    if (!ps2_wait_output_buffer()) return false;
    *config = inb(PS2_DATA_PORT);

    return true;
}

bool ps2_write_config(uint8_t config) {
    if (!ps2_wait_input_buffer()) return false;
    outb(PS2_CMD_PORT, PS2_CMD_WRITE_CONFIG);

    if (!ps2_wait_input_buffer()) return false;
    outb(PS2_DATA_PORT, config);

    return true;
}

bool ps2_controller_self_test(void) {
    if (!ps2_wait_input_buffer()) return false;

    outb(PS2_CMD_PORT, PS2_CMD_SELF_TEST);

    if (!ps2_wait_output_buffer()) return false;

    uint8_t response = inb(PS2_DATA_PORT);

    if (response != PS2_CMD_SELF_TEST_RESPONSE) return false;

    return true;
}

bool ps2_first_port_test(void) {
    if (!ps2_wait_input_buffer()) return false;

    outb(PS2_CMD_PORT, PS2_CMD_TEST_FIRST_PORT);

    if (!ps2_wait_output_buffer()) return false;

    uint8_t response = inb(PS2_DATA_PORT);

    if (response != PS2_CMD_TEST_FIRST_PORT_RESPONSE)
        return false;

    return true;
}

bool ps2_second_port_test(void) {
    if (!ps2_wait_input_buffer()) return false;

    outb(PS2_CMD_PORT, PS2_CMD_TEST_SECOND_PORT);

    if (!ps2_wait_output_buffer()) return false;

    uint8_t response = inb(PS2_DATA_PORT);

    if (response != PS2_CMD_TEST_SECOND_PORT_RESPONSE)
        return false;

    return true;
}

bool ps2_enable_first_port(void) {
    if (!ps2_wait_input_buffer()) return false;

    outb(PS2_CMD_PORT, PS2_CMD_ENABLE_FIRST);

    return true;
}

bool ps2_enable_second_port(void) {
    if (!ps2_wait_input_buffer()) return false;

    outb(PS2_CMD_PORT, PS2_CMD_ENABLE_SECOND);

    return true;
}

bool ps2_has_second_port(void) {
    if (!ps2_enable_second_port())
        return false;

    uint8_t config = 0;

    if (!ps2_read_config(&config)) {
        ps2_disable_second_port();
        return false;
    }

    bool available = !(config & PS2_CONFIG_SECOND_CLOCK);

    if (!ps2_disable_second_port())
        return false;

    return available;
}


bool ps2_configure() {
    uint8_t config = 0;
    if (!ps2_read_config(&config)) return false;

    config &= ~PS2_CONFIG_FIRST_IRQ;    // Disable first IRQ
    config &= ~PS2_CONFIG_SECOND_IRQ;   // Disable second IRQ
    config &= ~PS2_CONFIG_TRANSLATION;  // Disable translation

    config |=  PS2_CONFIG_FIRST_CLOCK;  // Disable first port clock

    if (controller.second_port_exists)
        config |=  PS2_CONFIG_SECOND_CLOCK; // Disable second port clock

    if (!ps2_write_config(config)) return false;

    // verifying
    if (!ps2_read_config(&config)) return false;
    
    if (
        (config & PS2_CONFIG_FIRST_IRQ)     ||  // Bit 0 must be 0
        (config & PS2_CONFIG_SECOND_IRQ)    ||  // Bit 1 must be 0
        (config & PS2_CONFIG_TRANSLATION)   ||  // Bit 6 must be 0
        !(config & PS2_CONFIG_FIRST_CLOCK)      // Bit 4 must be 1
    )   return false;

    if (controller.second_port_exists && !(config & PS2_CONFIG_SECOND_CLOCK)) // Bit 5 must be 1
        return false;

    return true;
}

bool ps2_controller_init(void) {
    const struct rsdp* rsdp = nullptr;

    if (!acpi_get_rsdp(&rsdp)) goto failure;

    const struct acpi_sdt_header *rsdt = acpi_get_rsdt(rsdp);
    if (rsdt == nullptr) goto failure;

    const struct acpi_fadt *fadt =  acpi_get_fadt(rsdt);
    if (fadt == nullptr) goto failure;

    if (!acpi_has_8042_controller(fadt)) goto failure;
    
    if (!ps2_disable_ports()) goto failure;
    if (!ps2_flush_output_buffer()) goto failure;

    if (!ps2_controller_self_test()) goto failure;

    if (!ps2_disable_ports()) goto failure;
    if (!ps2_flush_output_buffer()) goto failure;

    controller.second_port_exists = ps2_has_second_port();

    controller.first_port_works   = ps2_first_port_test();
    
    controller.second_port_works  = false;
    if (controller.second_port_exists) {
        if (ps2_enable_second_port())
            controller.second_port_works = ps2_second_port_test();
    }

    if (!ps2_disable_ports()) goto failure;
    if (!ps2_flush_output_buffer()) goto failure;

    if (!ps2_configure()) goto failure;

    controller.initialized = true;

    return true;

    failure:
        controller = (struct ps2_controller){0};
        return false;
}

const struct ps2_controller* ps2_controller_get_state() {
    return &controller;
}

bool ps2_enable_first_port_irq(void) {
    uint8_t config = 0;
    if (!ps2_read_config(&config)) return false;

    config |= PS2_CONFIG_FIRST_IRQ;    // Enable first IRQ

    if (!ps2_write_config(config)) return false;

    // verifying
    if (!ps2_read_config(&config)) return false;

    if (!(config & PS2_CONFIG_FIRST_IRQ)) return false;

    return true;
}