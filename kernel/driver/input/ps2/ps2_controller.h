#pragma once

#include <stdint.h>
#include <kernel/defs.h>


struct ps2_controller {
    bool initialized;
    bool second_port_exists;
    bool first_port_works;
    bool second_port_works;
};

uint8_t ps2_read_status(void);
uint8_t ps2_read_data(void);

void ps2_write_command(uint8_t command);
void ps2_write_data(uint8_t data);

bool ps2_wait_input_buffer(void);
bool ps2_wait_output_buffer(void);

bool ps2_disable_ports(void);

bool ps2_disable_first_port(void);
bool ps2_disable_second_port(void);

bool ps2_enable_first_port(void);
bool ps2_enable_second_port(void);

bool ps2_enable_first_port_irq(void);

bool ps2_flush_output_buffer(void);

bool ps2_read_config(uint8_t *config);
bool ps2_write_config(uint8_t config);

bool ps2_controller_self_test(void);

bool ps2_first_port_test(void);
bool ps2_second_port_test(void);

bool ps2_has_second_port(void);

bool ps2_configure();

bool ps2_controller_init(void);

const struct ps2_controller* ps2_controller_get_state();