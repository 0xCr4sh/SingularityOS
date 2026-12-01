#pragma once

#include "keycodes.h"

struct key_event {
    enum key_code key;
    bool pressed;
};