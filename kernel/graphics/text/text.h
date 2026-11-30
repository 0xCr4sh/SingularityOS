
/**
 * @file text.h
 * @brief Declares bitmap-font text rendering routines.
 *
 * @details Provides an interface for rendering individual glyphs and
 *          null-terminated character strings onto the kernel framebuffer.
 *
 *          Uses bitmap font data to determine which pixels belong to
 *          the foreground and background of each rendered character.
 *
 *          Supports basic text control characters, including newline,
 *          carriage return, and horizontal tab.
 *
 * @note Depends on the bitmap font interface defined in font.h.
 *
 * @note Rendering is performed directly on the framebuffer without
 *       dynamic memory allocation.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @bug No known bugs.
 */

#pragma once

#include <kernel/graphics/font/font.h>
#include <stdint.h>

/**
 * @brief Draws a single glyph onto the framebuffer.
 *
 * Retrieves the bitmap for the specified glyph and examines each pixel.
 * Set bits are rendered using the foreground color, while unset bits
 * are rendered using the background color.
 *
 * Glyph rows are stored as sequences of bytes, with the most significant
 * bit representing the leftmost pixel in each byte.
 *
 * @param font Pointer to the font containing the glyph data.
 * @param glyph_index Zero-based index of the glyph to draw.
 * @param x Horizontal pixel coordinate of the glyph's top-left corner.
 * @param y Vertical pixel coordinate of the glyph's top-left corner.
 * @param foreground Color used for set bits in the glyph bitmap.
 * @param background Color used for unset bits in the glyph bitmap.
 *
 * @note Does nothing if the font is invalid or the glyph cannot be retrieved.
 * @note Pixels outside the framebuffer boundaries are ignored by the
 *       framebuffer drawing implementation.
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
 * Renders each character using text_draw_char() and advances the
 * horizontal drawing position by the font width.
 *
 * Supports the following control characters:
 *
 * - '\n' (newline): Resets the horizontal position to the starting
 *   coordinate and advances vertically by one glyph height.
 * - '\r' (carriage return): Resets the horizontal position to the
 *   starting coordinate without changing the vertical position.
 * - '\t' (horizontal tab): Advances horizontally by four glyph widths.
 *
 * All other characters are interpreted as glyph indices and rendered
 * using the supplied font.
 *
 * @param font Pointer to the font used to render the string.
 * @param str Null-terminated string to draw.
 * @param x Horizontal pixel coordinate of the string's starting position.
 * @param y Vertical pixel coordinate of the string's starting position.
 * @param foreground Color used for foreground pixels.
 * @param background Color used for background pixels.
 *
 * @note Does nothing if @p font or @p str is NULL.
 * @note Characters are interpreted as unsigned 8-bit glyph indices.
 * @note String rendering does not perform automatic line wrapping.
 */
void text_draw_string(
    const struct font *font,
    const char *str,
    uint64_t x,
    uint64_t y,
    uint32_t foreground,
    uint32_t background
);
