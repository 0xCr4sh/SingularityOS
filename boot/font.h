/**
 * @file font.h
 * @brief Defines the font structure used by the kernel's text rendering system.
 *
 * @details Stores the bitmap font data and its metadata, including glyph
 *          dimensions, glyph count, and the location of glyph bitmap data.
 *
 *          The font data is referenced directly rather than copied, so the
 *          memory containing it must remain valid for as long as the font
 *          is being used.
 *
 * @author Ridham
 * @date 2026-10-29
 */

#pragma once


#include <stdint.h>
#include <stddef.h>

/**
 * @brief Represents a bitmap font loaded into memory.
 *
 * @details Contains metadata describing the font and a pointer to its
 *          underlying bitmap data.
 *
 *          Glyphs are stored consecutively in the font data, with each glyph
 *          occupying `bytes_per_glyph` bytes. The first glyph's bitmap data
 *          begins at `glyph_data_offset`.
 */
struct font {
    /**
     * @brief Pointer to the raw font data.
     *
     * @details Points to the original font data in memory. This structure
     *          does not own or manage the memory.
     */
    const uint8_t *data;

    /** @brief Total size of the font data in bytes. */
    size_t size;

    /** @brief Width of each glyph in pixels. */
    uint32_t width;

    /** @brief Height of each glyph in pixels. */
    uint32_t height;

    /** @brief Total number of glyphs contained in the font. */
    uint32_t glyph_count;

    /**
     * @brief Size of each glyph's bitmap data in bytes.
     *
     * @details Includes all rows of a glyph, including any unused bits
     *          required to align rows to whole bytes.
     */
    uint32_t bytes_per_glyph;

    /**
     * @brief Byte offset from the beginning of the font data to the first
     *        glyph's bitmap data.
     */
    size_t glyph_data_offset;
};
