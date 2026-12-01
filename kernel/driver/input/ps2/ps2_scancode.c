#include "ps2_scancode.h"

bool ps2_scancode_decode(
    struct ps2_scancode_decoder* decoder,
    uint8_t byte,
    struct ps2_key_event* event
) {
    if (!decoder || !event) return false;

    if (byte == 0xE0) {
        decoder->extended_pending = true;
        return false;
    }

    if (byte == 0xF0) {
        decoder->break_pending = true;
        return false;
    }

    if (byte == 0xE1) {
        decoder->pause_bytes_remaining = 7;
        decoder->break_pending = false;
        decoder->extended_pending = false;

        return false;
    }

    if (decoder->pause_bytes_remaining > 0) {
        decoder->pause_bytes_remaining--;
        return false;
    }

    event->extended = decoder->extended_pending;
    event->pressed  = !decoder->break_pending;
    event->scancode = byte;

    *decoder = (struct ps2_scancode_decoder){0};

    return true;
}