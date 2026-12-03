#include <stddef.h>
#include "ps2_keyboard.h"
#include "ps2_controller.h"
#include "ps2_keymap.h"
#include <kernel/lib/data_structures/circular_queue/circular_queue.h>
#include <kernel/arch/x86_64/interrupts/irq_dispatcher.h>
#include <kernel/arch/x86_64/interrupts/interrupts.h>
#include <kernel/arch/x86_64/io/io.h>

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


static struct circular_queue scancode_queue;
static struct ps2_keyboard keyboard = {0};

static void keyboard_irq_handler(struct interrupt_frame* frame) {
    (void)frame;

    uint8_t status = inb(0x64);

    if (!(status & 0x01))
        return;

    if (status & 0x20)
        return;

    uint8_t scancode = inb(0x60);

    circular_queue_enqueue(
        &scancode_queue,
        &scancode,
        sizeof(scancode)
    );
}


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

    circular_queue_init(&scancode_queue);

    if (!irq_register_handler(1, keyboard_irq_handler)) return false;
    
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

bool ps2_keyboard_get_scancode(uint8_t* scancode) {
    if (!scancode) return false;

    uint64_t rflags = irq_save();
    
    if (!circular_queue_dequeue(&scancode_queue, scancode, sizeof(uint8_t))) {
        irq_restore(rflags);
        return false;
    }

    irq_restore(rflags);

    return true;
}

void ps2_keyboard_process_input(struct ps2_scancode_decoder* decoder, struct keyboard_state* state) {
    if (!decoder || !state) return;


    uint8_t scancode;
    while (ps2_keyboard_get_scancode(&scancode)) {
        struct ps2_key_event event;

        if (!ps2_scancode_decode(decoder, scancode, &event))
            continue;

        ps2_keyboard_process_event(state, &event);
    }
}