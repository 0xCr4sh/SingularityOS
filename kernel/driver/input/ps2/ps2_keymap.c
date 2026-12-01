#include "ps2_keymap.h"


/**
 * @brief Scancode Set 2 lookup table.
 *
 * First dimension:
 *   0 = Normal scancodes
 *   1 = Extended scancodes (E0 prefix)
 *
 * Second dimension:
 *   Raw scancode byte.
 *
 * Unspecified entries default to KEY_UNKNOWN.
 */
static const enum key_code scancode_set2[2][256] = {

    /* =====================================================
     * Normal scancodes
     * ===================================================== */
    [0] = {
        /* Function keys */
        [0x01] = KEY_F9,
        [0x03] = KEY_F5,
        [0x04] = KEY_F3,
        [0x05] = KEY_F1,
        [0x06] = KEY_F2,
        [0x07] = KEY_F12,
        [0x09] = KEY_F10,
        [0x0A] = KEY_F8,
        [0x0B] = KEY_F6,
        [0x0C] = KEY_F4,
        [0x78] = KEY_F11,
        [0x83] = KEY_F7,

        /* Number row */
        [0x16] = KEY_1,
        [0x1E] = KEY_2,
        [0x26] = KEY_3,
        [0x25] = KEY_4,
        [0x2E] = KEY_5,
        [0x36] = KEY_6,
        [0x3D] = KEY_7,
        [0x3E] = KEY_8,
        [0x46] = KEY_9,
        [0x45] = KEY_0,

        /* Alphabet */
        [0x1C] = KEY_A,
        [0x32] = KEY_B,
        [0x21] = KEY_C,
        [0x23] = KEY_D,
        [0x24] = KEY_E,
        [0x2B] = KEY_F,
        [0x34] = KEY_G,
        [0x33] = KEY_H,
        [0x43] = KEY_I,
        [0x3B] = KEY_J,
        [0x42] = KEY_K,
        [0x4B] = KEY_L,
        [0x3A] = KEY_M,
        [0x31] = KEY_N,
        [0x44] = KEY_O,
        [0x4D] = KEY_P,
        [0x15] = KEY_Q,
        [0x2D] = KEY_R,
        [0x1B] = KEY_S,
        [0x2C] = KEY_T,
        [0x3C] = KEY_U,
        [0x2A] = KEY_V,
        [0x1D] = KEY_W,
        [0x22] = KEY_X,
        [0x35] = KEY_Y,
        [0x1A] = KEY_Z,

        /* Punctuation */
        [0x0E] = KEY_GRAVE,
        [0x4E] = KEY_MINUS,
        [0x55] = KEY_EQUAL,
        [0x54] = KEY_LEFT_BRACKET,
        [0x5B] = KEY_RIGHT_BRACKET,
        [0x5D] = KEY_BACKSLASH,
        [0x4C] = KEY_SEMICOLON,
        [0x52] = KEY_APOSTROPHE,
        [0x41] = KEY_COMMA,
        [0x49] = KEY_PERIOD,
        [0x4A] = KEY_SLASH,

        /* Modifiers */
        [0x12] = KEY_LEFT_SHIFT,
        [0x59] = KEY_RIGHT_SHIFT,
        [0x14] = KEY_LEFT_CTRL,
        [0x11] = KEY_LEFT_ALT,

        /* Editing and whitespace */
        [0x29] = KEY_SPACE,
        [0x5A] = KEY_ENTER,
        [0x0D] = KEY_TAB,
        [0x66] = KEY_BACKSPACE,
        [0x76] = KEY_ESCAPE,

        /* Lock keys */
        [0x58] = KEY_CAPS_LOCK,
        [0x77] = KEY_NUM_LOCK,
        [0x7E] = KEY_SCROLL_LOCK,

        /* Numpad */
        [0x69] = KEY_NUMPAD_1,
        [0x72] = KEY_NUMPAD_2,
        [0x7A] = KEY_NUMPAD_3,
        [0x6B] = KEY_NUMPAD_4,
        [0x73] = KEY_NUMPAD_5,
        [0x74] = KEY_NUMPAD_6,
        [0x6C] = KEY_NUMPAD_7,
        [0x75] = KEY_NUMPAD_8,
        [0x7D] = KEY_NUMPAD_9,
        [0x70] = KEY_NUMPAD_0,
        [0x71] = KEY_NUMPAD_DECIMAL,
        [0x79] = KEY_NUMPAD_ADD,
        [0x7B] = KEY_NUMPAD_SUBTRACT,
        [0x7C] = KEY_NUMPAD_MULTIPLY,
    },

    /* =====================================================
     * Extended scancodes (E0 prefix)
     * ===================================================== */
    [1] = {
        /* Modifiers */
        [0x14] = KEY_RIGHT_CTRL,
        [0x11] = KEY_RIGHT_ALT,
        [0x1F] = KEY_LEFT_SUPER,
        [0x27] = KEY_RIGHT_SUPER,

        /* Navigation */
        [0x75] = KEY_UP,
        [0x72] = KEY_DOWN,
        [0x6B] = KEY_LEFT,
        [0x74] = KEY_RIGHT,
        [0x6C] = KEY_HOME,
        [0x69] = KEY_END,
        [0x7D] = KEY_PAGE_UP,
        [0x7A] = KEY_PAGE_DOWN,
        [0x70] = KEY_INSERT,
        [0x71] = KEY_DELETE,

        /* Extended numpad */
        [0x5A] = KEY_NUMPAD_ENTER,
        [0x4A] = KEY_NUMPAD_DIVIDE,

        /* Special */
        [0x2F] = KEY_MENU,

        /* Multimedia */
        [0x15] = KEY_MEDIA_PREVIOUS,
        [0x4D] = KEY_MEDIA_NEXT,
        [0x3B] = KEY_MEDIA_STOP,
        [0x34] = KEY_MEDIA_PLAY_PAUSE,
        [0x21] = KEY_VOLUME_DOWN,
        [0x32] = KEY_VOLUME_UP,
        [0x23] = KEY_VOLUME_MUTE,
    }
};

enum key_code ps2_scancode_to_key(const struct ps2_key_event* event) {
    if (!event) return KEY_UNKNOWN;

    return scancode_set2[event->extended][event->scancode];
}

struct key_event ps2_key_event_to_generic(const struct ps2_key_event* event) {
    if (!event) return (struct key_event){KEY_UNKNOWN, false};
    return (struct key_event){ps2_scancode_to_key(event), event->pressed};
}