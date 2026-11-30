/**
 * @file console.c
 * @brief Implements the kernel framebuffer text console.
 *
 * @details Provides the implementation of the kernel's text-based
 *          console, rendering characters and formatted strings
 *          directly onto the framebuffer.
 *
 *          Initializes and maintains the bootloader-provided font,
 *          tracks the console cursor position, and manages the
 *          foreground and background text colors.
 *
 *          Implements character output, string output, formatted
 *          printing, literal string rendering, and framebuffer
 *          clearing.
 *
 *          Also provides automatic horizontal line wrapping and
 *          vertical scrolling by moving existing framebuffer
 *          contents and clearing the newly available text rows.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @note Depends on the framebuffer, font rendering, string,
 *       formatting, and memory utility subsystems.
 *
 * @note The console uses framebuffer pixel coordinates for cursor
 *       positioning and framebuffer pitch for memory operations.
 *
 * @warning The console must be initialized with valid bootloader
 *          framebuffer and font information before rendering text.
 *
 * @bug No known bugs.
 *//**
 * @file console.c
 * @brief Implements the kernel framebuffer text console.
 *
 * @details Provides the implementation of the kernel's text-based
 *          console, rendering characters and formatted strings
 *          directly onto the framebuffer.
 *
 *          Initializes and maintains the bootloader-provided font,
 *          tracks the console cursor position, and manages the
 *          foreground and background text colors.
 *
 *          Implements character output, string output, formatted
 *          printing, literal string rendering, and framebuffer
 *          clearing.
 *
 *          Also provides automatic horizontal line wrapping and
 *          vertical scrolling by moving existing framebuffer
 *          contents and clearing the newly available text rows.
 *
 * @author ridham
 * @date 2026-11-30
 *
 * @note Depends on the framebuffer, font rendering, string,
 *       formatting, and memory utility subsystems.
 *
 * @note The console uses framebuffer pixel coordinates for cursor
 *       positioning and framebuffer pitch for memory operations.
 *
 * @warning The console must be initialized with valid bootloader
 *          framebuffer and font information before rendering text.
 *
 * @bug No known bugs.
 */

#include <stdarg.h>
#include <kernel/graphics/framebuffer/framebuffer.h>
#include <kernel/lib/string/stringfuncs.h>
#include <kernel/lib/format/format.h>
#include <kernel/lib/memory/memory.h>
#include <kernel/graphics/text/text.h>
#include "console.h"

/* Parsed font loaded from the bootloader's font module. */
static struct font boot_font;

/* Cursor position in framebuffer pixel coordinates. */
static uint64_t cursor_x = 0;
static uint64_t cursor_y = 0;

/* Framebuffer dimensions in pixels. */
static uint64_t fb_width = 0;
static uint64_t fb_height = 0;

/* Default console colors: white text on a black background. */
static uint32_t foreground_color = 0x00FFFFFF;
static uint32_t background_color = 0x00000000;

/*
 * Initializes the console.
 *
 * Parses the font supplied by the bootloader and stores the
 * framebuffer dimensions for cursor positioning and scrolling.
 */
bool console_init(const struct boot_info *boot)
{
    int boot_font_status = font_init(
        &boot_font,
        boot->font.address,
        boot->font.size);

    /* The console cannot render text without a valid font. */
    if (!boot_font_status)
    {
        return 0;
    }

    fb_height = boot->framebuffer.height;
    fb_width = boot->framebuffer.width;

    return 1;
}

/*
 * Writes a single character to the console.
 *
 * Special characters update the cursor instead of being rendered.
 * Ordinary characters are drawn using the current font and colors.
 */
void console_putchar(char c)
{
    /* Reject calls made before font initialization. */
    if (!boot_font.data)
        return;

    /* Make room if the next character would exceed the screen bounds. */
    console_use_scroll();

    switch (c)
    {
    case '\n':
        /* Start a new line. */
        cursor_x = 0;
        cursor_y += boot_font.height;
        break;

    case '\r':
        /* Return to the beginning of the current line. */
        cursor_x = 0;
        break;

    case '\t':
        /* Advance by four character widths. */
        cursor_x += boot_font.width * 4;
        break;

    default:
        /* Draw the character and advance the cursor horizontally. */
        text_draw_char(
            &boot_font,
            (uint8_t)c,
            cursor_x,
            cursor_y,
            foreground_color,
            background_color);

        cursor_x += boot_font.width;
        break;
    }
}

/*
 * Writes a null-terminated string to the console.
 *
 * Special characters are interpreted rather than drawn as glyphs.
 * Ordinary characters are rendered using the current font and colors.
 */
void console_write(const char *str)
{
    if (!str || !boot_font.data)
        return;

    while (*str)
    {
        console_putchar(*str);
        str++;
    }
}

/*
 * Prints formatted output using a small subset of printf formatting.
 *
 * Each supported format specifier retrieves its corresponding
 * argument and forwards the result to the appropriate console function.
 */
void console_printf(const char *format, ...)
{
    char buffer[2048];

    va_list args;
    va_start(args, format);

    vformat_string(buffer, sizeof(buffer), format, args);

    va_end(args);

    console_write(buffer);
}

/*
 * Clears the entire framebuffer and resets the cursor.
 *
 * The next character will be printed at the top-left corner.
 */
void console_clear(void)
{
    framebuffer_clear(0x00);
    cursor_x = 0;
    cursor_y = 0;
}

/*
 * Changes the colors used for subsequent text rendering.
 */
void console_setcolor(uint32_t foreground, uint32_t background)
{
    foreground_color = foreground;
    background_color = background;
}

/*
 * Prints a string literally, one character at a time.
 *
 * Unlike console_write(), this function does not interpret special
 * characters. It is useful for output that has already been formatted,
 * such as the string representation of an integer.
 */
void console_rawprint(char *str)
{
    if (!str || !boot_font.data)
        return;

    while (*str)
    {
        /* Ensure the next glyph fits before drawing it. */
        console_use_scroll();

        text_draw_char(
            &boot_font,
            (uint8_t)*str,
            cursor_x,
            cursor_y,
            foreground_color,
            background_color);

        cursor_x += boot_font.width;
        str++;
    }
}


/*
 * Keeps the cursor within the framebuffer by wrapping and scrolling.
 *
 * Horizontal wrapping:
 *   If another character would exceed the framebuffer width, move
 *   the cursor to the beginning of the next text line.
 *
 * Vertical scrolling:
 *   If another text row would exceed the framebuffer height, move
 *   the existing framebuffer contents upward by one font height.
 *   Then clear the bottom rows so new text can be drawn there.
 *
 * The framebuffer pitch is measured in bytes per row, so it is used
 * to calculate memory offsets and the number of bytes to move or clear.
 */
void console_use_scroll(void)
{
    /* Wrap to the next text line if another glyph will not fit. */
    if (cursor_x + boot_font.width > fb_width)
    {
        cursor_x = 0;
        cursor_y += boot_font.height;
    }

    /* Scroll if the next complete glyph would extend beyond the screen. */
    if (cursor_y + boot_font.height > fb_height)
    {
        /*
         * Move everything upward by one text row.
         *
         * memmove() is required because the source and destination
         * memory ranges overlap.
         */
        memmove(
            (void *)get_framebuffer_address(),
            (void *)(get_framebuffer_address() + get_framebuffer_pitch() * boot_font.height),
            get_framebuffer_pitch() * (fb_height - boot_font.height));

        /*
         * Clear the bottom text row.
         *
         * The pitch converts the row position into a byte offset.
         * Clearing with zero produces black for a zero-valued pixel
         * representation in this framebuffer.
         */
        memset(
            (void *)(get_framebuffer_address() + get_framebuffer_pitch() * (fb_height - boot_font.height)),
            0x00,
            get_framebuffer_pitch() * boot_font.height);

        /* Keep the cursor at the corresponding position after scrolling. */
        cursor_y -= boot_font.height;
    }
}