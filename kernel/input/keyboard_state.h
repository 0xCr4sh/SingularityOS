#pragma once

#include <kernel/defs.h>
#include "keycodes.h"
#include "key_event.h"

struct keyboard_state {
    bool down[KEY_CODE_COUNT];
    bool pressed[KEY_CODE_COUNT];
    bool released[KEY_CODE_COUNT];
};

void keyboard_begin_frame(struct keyboard_state* state);

void keyboard_process_event(
    struct keyboard_state* state,
    const struct key_event* event
);

bool keyboard_is_key_down(
    const struct keyboard_state* state,
    enum key_code key
);

bool keyboard_is_key_pressed(
    const struct keyboard_state* state,
    enum key_code key
);

bool keyboard_is_key_released(
    const struct keyboard_state* state,
    enum key_code key
);