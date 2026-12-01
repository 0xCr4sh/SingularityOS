#pragma once

#include <kernel/defs.h>
#include <stdint.h>

struct ps2_key_event {
    uint8_t scancode;
    bool extended;
    bool pressed;
};

struct ps2_scancode_decoder {
    bool break_pending;
    bool extended_pending;
    uint8_t pause_bytes_remaining;
};

bool ps2_scancode_decode(
    struct ps2_scancode_decoder* decoder,
    uint8_t byte,
    struct ps2_key_event* event
);