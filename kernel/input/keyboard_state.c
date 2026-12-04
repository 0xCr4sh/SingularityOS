#include "keyboard_state.h"
#include <kernel/lib/memory/memory.h>


void keyboard_begin_frame(struct keyboard_state* state) {
    memset(state->pressed,  0, (size_t)KEY_CODE_COUNT * sizeof(bool));
    memset(state->released, 0, (size_t)KEY_CODE_COUNT * sizeof(bool));
}


void keyboard_process_event(
    struct keyboard_state* state,
    const struct key_event* event
) {
    if (!state || !event) return;

    if (event->key <= KEY_UNKNOWN || event->key >= KEY_CODE_COUNT) return;

    if (!state->down[event->key] && event->pressed)
        state->pressed[event->key]  = true;
    else
        state->pressed[event->key]  = false;
            
    if (state->down[event->key] && !event->pressed)
        state->released[event->key]  = true;
    else
        state->released[event->key]  = false;

    state->down[event->key] = event->pressed;
}

bool keyboard_is_key_pressed(
    const struct keyboard_state* state,
    enum key_code key
) {
    if (!state) return false;

    if (key <= KEY_UNKNOWN || key >= KEY_CODE_COUNT)
        return false;

    return state->pressed[key];
}

bool keyboard_is_key_down(
    const struct keyboard_state* state,
    enum key_code key
) {
    if (!state) return false;

    if (key <= KEY_UNKNOWN || key >= KEY_CODE_COUNT)
        return false;

    return state->down[key];
}


bool keyboard_is_key_released(
    const struct keyboard_state* state,
    enum key_code key
) {
    if (!state) return false;

    if (key <= KEY_UNKNOWN || key >= KEY_CODE_COUNT)
        return false;

    return state->released[key];
}