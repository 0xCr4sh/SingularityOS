/**
 * @file text.c
 * @brief Implements bitmap-font character and string rendering.
 *
 * @details Provides implementations for rendering individual glyphs
 *          and null-terminated strings directly onto the kernel framebuffer.
 *
 *          Individual glyphs are rendered by examining their bitmap data
 *          pixel by pixel. Set bits are mapped to the foreground color,
 *          while unset bits are mapped to the background color.
 *
 *          String rendering builds upon the individual glyph rendering
 *          routine and advances the drawing position according to the
 *          font dimensions.
 *
 *          Supports basic text control characters, including newline,
 *          carriage return, and horizontal tab.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @note Uses the bitmap font interface provided by font.h.
 *
 * @note Rendering is performed directly through the framebuffer
 *       pixel drawing interface.
 *
 * @warning The supplied font must be successfully initialized before
 *          being used for rendering.
 *
 * @bug No known bugs.
 */


#include "text.h"
#include <kernel/graphics/framebuffer/framebuffer.h>

/**
 * @brief Draws a single glyph onto the framebuffer.
 *
 * Retrieves the glyph bitmap and examines each pixel. Set bits are rendered
 * using the foreground color, while unset bits are rendered using the
 * background color.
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
 * @note Returns without drawing if the glyph bitmap cannot be retrieved.
 */
void text_draw_char(
    const struct font *font,
    uint32_t glyph_index,
    uint64_t x,
    uint64_t y,
    uint32_t foreground,
    uint32_t background
)
{
    const uint8_t* glyph = font_get_glyph(font, glyph_index);

    if (!glyph)
    {
        return;
    }

    uint32_t row_bytes = (font->width + 7) / 8;

    for (uint32_t gy = 0; gy < font->height; gy++)
    for (uint32_t gx = 0; gx < font->width; gx++)
    {
        uint32_t byte_index = gy * row_bytes + gx / 8;
        uint8_t bit_mask = 0x80 >> (gx % 8);

        uint32_t color = (glyph[byte_index] & bit_mask)
            ? foreground
            : background;

        framebuffer_putpixel(x + gx, y + gy, color);
    }
}

/**
 * @brief Draws a null-terminated string onto the framebuffer.
 *
 * Renders each character using text_draw_char() and advances the drawing
 * position by the font width. Newline, carriage return, and tab characters
 * are handled separately.
 *
 * @param font Pointer to the font used to render the string.
 * @param str Null-terminated string to draw.
 * @param x Horizontal pixel coordinate of the string's starting position.
 * @param y Vertical pixel coordinate of the string's starting position.
 * @param foreground Color used for foreground pixels.
 * @param background Color used for background pixels.
 *
 * @note Returns without drawing if @p font or @p str is NULL.
 */
void text_draw_string(
    const struct font *font,
    const char *str,
    uint64_t x,
    uint64_t y,
    uint32_t foreground,
    uint32_t background
)
{
    if (!font || !str)
        return;

    uint64_t start_x = x;

    while (*str) {
        if (*str == '\n') {
            x = start_x;
            y += font->height;
            str++;
            continue;
        }

        if (*str == '\r') {
            x = start_x;
            str++;
            continue;
        }

        if (*str == '\t') {
            x += font->width * 4;
            str++;
            continue;
        }

        text_draw_char(
            font,
            (uint8_t)*str,
            x,
            y,
            foreground,
            background
        );

        x += font->width;
        str++;
    }
}