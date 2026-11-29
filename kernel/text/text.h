/**
 * @file text.h
 * @brief Declares functions for rendering characters and strings using a bitmap font.
 */

#pragma once

#include "font.h"
#include <stdint.h>

/**
 * @brief Draws a single glyph onto the framebuffer.
 *
 * Renders the bitmap for the specified glyph using the provided foreground
 * and background colors. Pixels outside the framebuffer boundaries are
 * ignored by the framebuffer drawing implementation.
 *
 * @param font Pointer to the font containing the glyph data.
 * @param glyph_index Zero-based index of the glyph to draw.
 * @param x Horizontal pixel coordinate of the glyph's top-left corner.
 * @param y Vertical pixel coordinate of the glyph's top-left corner.
 * @param foreground Color used for set bits in the glyph bitmap.
 * @param background Color used for unset bits in the glyph bitmap.
 *
 * @note Does nothing if the font is invalid or the glyph cannot be retrieved.
 */
void text_draw_char(
    const struct font *font,
    uint32_t glyph_index,
    uint64_t x,
    uint64_t y,
    uint32_t foreground,
    uint32_t background
);

/**
 * @brief Draws a null-terminated string onto the framebuffer.
 *
 * Characters are drawn consecutively using the specified font.
 * Supports newline (`\n`), carriage return (`\r`), and tab (`\t`)
 * characters.
 *
 * - `\n` moves the cursor to the starting horizontal position and advances
 *   vertically by one glyph height.
 * - `\r` resets the horizontal position to the starting position.
 * - `\t` advances horizontally by four glyph widths.
 *
 * @param font Pointer to the font used to render the string.
 * @param str Null-terminated string to draw.
 * @param x Horizontal pixel coordinate of the string's starting position.
 * @param y Vertical pixel coordinate of the string's starting position.
 * @param foreground Color used for foreground pixels.
 * @param background Color used for background pixels.
 *
 * @note Does nothing if @p font or @p str is NULL.
 */
void text_draw_string(
    const struct font *font,
    const char *str,
    uint64_t x,
    uint64_t y,
    uint32_t foreground,
    uint32_t background
);