#include <stddef.h>
#include "ps2_keyboard.h"
#include "ps2_controller.h"
#include "ps2_keymap.h"

#define PS2_KEYBOARD_CMD_RESET          0xFF
#define PS2_KEYBOARD_RESPONSE_ACK       0xFA
#define PS2_KEYBOARD_RESPONSE_BAT       0xAA
#define PS2_KEYBOARD_RESPONSE_RESEND    0xFE

#define PS2_KEYBOARD_RESPONSE_SELF_TEST_FAILURE1   0xFC
#define PS2_KEYBOARD_RESPONSE_SELF_TEST_FAILURE2   0xFD

#define PS2_KEYBOARD_CMD_DISABLE_SCANNING 0xF5
#define PS2_KEYBOARD_CMD_ENABLE_SCANNING  0xF4

#define PS2_KEYBOARD_CMD_SET_SCANCODE_SET  0xF0

#define PS2_KEYBOARD_SCANCODE_SET_1        0x01
#define PS2_KEYBOARD_SCANCODE_SET_2        0x02
#define PS2_KEYBOARD_SCANCODE_SET_3        0x03

#define PS2_KEYBOARD_CMD_MAX_ATTEMPTS 5


struct ps2_keyboard keyboard = {0};


bool ps2_keyboard_send(uint8_t data) {
    if (!ps2_wait_input_buffer()) return false;
    ps2_write_data(data);

    return true;
}


bool ps2_keyboard_read(uint8_t* data) {
    if (!data) return false;

    if (!ps2_wait_output_buffer()) return false;
    *data = ps2_read_data();

    return true;
}


bool ps2_keyboard_reset(void) {
    keyboard.initialized = false;

    const struct ps2_controller* state = ps2_controller_get_state();
    if (!state->initialized || !state->first_port_works) goto failure;

    if (!ps2_enable_first_port()) goto failure;

    if (!ps2_keyboard_send_command(PS2_KEYBOARD_CMD_RESET)) goto failure;

    if (!ps2_wait_output_buffer()) goto failure;
    if (ps2_read_data() != PS2_KEYBOARD_RESPONSE_BAT) goto failure;

    return true;

    failure:
        keyboard = (struct ps2_keyboard){0};
        return false;
}


bool ps2_keyboard_disable_scanning(void) {
    if (!ps2_keyboard_send_command(PS2_KEYBOARD_CMD_DISABLE_SCANNING)) return false;

    keyboard.scanning_enabled = false;
    return true;
}


bool ps2_keyboard_enable_scanning(void) {
    if (!ps2_keyboard_send_command(PS2_KEYBOARD_CMD_ENABLE_SCANNING)) return false;

    keyboard.scanning_enabled = true;
    return true;
}


bool ps2_keyboard_send_command(uint8_t command) {
    if (!ps2_wait_input_buffer()) return false;
    ps2_write_data(command);

    for (int i = 0; i < PS2_KEYBOARD_CMD_MAX_ATTEMPTS; i++) {
        if (!ps2_wait_output_buffer()) return false;
        uint8_t response = ps2_read_data();

        if (response == PS2_KEYBOARD_RESPONSE_ACK)
            return true;

        if (response == PS2_KEYBOARD_RESPONSE_RESEND) {
            if (!ps2_wait_input_buffer()) return false;
            ps2_write_data(command);
            continue;
        }
        return false;
    }

    return false;
}


bool ps2_keyboard_set_scancode_set(uint8_t set)
{
    if (set < 1 || set > 3) return false;

    if (!ps2_keyboard_send_command(PS2_KEYBOARD_CMD_SET_SCANCODE_SET)) return false;

    if (!ps2_keyboard_send_command(set)) return false;

    keyboard.scancode_set = set;

    return true;
}


bool ps2_keyboard_init(void) {
    if (!ps2_keyboard_reset()) return false;

    if (!ps2_keyboard_disable_scanning()) return false;

    if (!ps2_keyboard_set_scancode_set(PS2_KEYBOARD_SCANCODE_SET_2)) return false;

    if (!ps2_keyboard_enable_scanning()) return false;

    keyboard.initialized = true;
    return true;
}


const struct ps2_keyboard* ps2_keyboard_get_state(void) {
    return &keyboard;
}


bool ps2_keyboard_poll(uint8_t* scancode) {
    if (!scancode) return false;

    uint8_t status = ps2_read_status();
    if (!(status & 0x01)) return false;

    *scancode = ps2_read_data();

    return true;
}

void ps2_keyboard_process_event(struct keyboard_state* state, const struct ps2_key_event* event) {
    if (!state || !event) return;

    struct key_event kevent = ps2_key_event_to_generic(event);
    if (kevent.key == KEY_UNKNOWN) return;

    keyboard_process_event(state, &kevent);
}