#pragma once

#include <kernel/defs.h>
#include <stdint.h>
#include <kernel/input/keyboard_state.h>
#include "ps2_scancode.h"

struct ps2_keyboard {
    bool initialized;
    bool scanning_enabled;
    uint8_t scancode_set;
};

bool ps2_keyboard_send(uint8_t data);
bool ps2_keyboard_read(uint8_t* data);

bool ps2_keyboard_send_command(uint8_t command);

bool ps2_keyboard_reset(void);

bool ps2_keyboard_disable_scanning(void);
bool ps2_keyboard_enable_scanning(void);

bool ps2_keyboard_set_scancode_set(uint8_t set);

bool ps2_keyboard_init(void);

bool ps2_keyboard_get_scancode(uint8_t* scancode);

const struct ps2_keyboard* ps2_keyboard_get_state(void);

bool ps2_keyboard_poll(uint8_t* scancode);

void ps2_keyboard_process_event(struct keyboard_state* state, const struct ps2_key_event* event);

void ps2_keyboard_process_input(struct ps2_scancode_decoder* decoder, struct keyboard_state* state);

bool ps2_keyboard_get_scancode(uint8_t* scancode);