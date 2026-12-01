#pragma once

#include "ps2_scancode.h"
#include <kernel/input/keycodes.h>
#include <kernel/input/key_event.h>

/**
 * @brief Converts a decoded Set 2 scancode into a logical key.
 *
 * @param event Decoded keyboard event.
 * @return Corresponding logical key, or KEY_UNKNOWN.
 */
enum key_code ps2_scancode_to_key(const struct ps2_key_event* event);


struct key_event ps2_key_event_to_generic(const struct ps2_key_event* event);