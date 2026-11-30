/**
 * @file font.h
 * @brief Declares font structures and font manipulation routines.
 *
 * @details Provides the interface for loading, validating, and accessing
 *          bitmap font data in the kernel.
 *
 *          Supports the PSF2 (PC Screen Font version 2) format, allowing
 *          the kernel to load bitmap fonts and retrieve individual glyphs
 *          for rendering text.
 *
 * @note Font data is not copied or dynamically allocated. The font
 *       structure retains a reference to the original font data.
 *
 * @warning The underlying font data must remain accessible and unchanged
 *          for the lifetime of the initialized font.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @bug No known bugs.
 */

#pragma once

#include <boot/font.h>
#include <kernel/defs.h>
#include <stdint.h>

/**
 * @brief Parses and validates PSF2 font data.
 *
 * Validates the font header, magic number, dimensions, glyph metadata,
 * and available glyph data before initializing the supplied font
 * structure.
 *
 * On success, the font structure retains references and metadata
 * describing the original font data.
 *
 * @param font Pointer to the font structure to initialize.
 * @param data Pointer to the raw PSF2 font file data.
 * @param size Size of the font data in bytes.
 *
 * @return true if the font data is valid and initialization succeeds,
 *         or false if validation or initialization fails.
 *
 * @note The font data is not copied. Its memory must remain valid
 *       for as long as the initialized font is used.
 * @note The supplied font structure is only initialized on success.
 */
bool font_init(struct font *font, const void *data, size_t size);

/**
 * @brief Retrieves the bitmap data for a glyph by index.
 *
 * Calculates and returns a pointer to the selected glyph's bitmap
 * within the original font data.
 *
 * Glyph indices are zero-based and must be within the range of
 * available glyphs.
 *
 * @param font Pointer to an initialized font structure.
 * @param index Zero-based index of the glyph to retrieve.
 *
 * @return Pointer to the glyph bitmap on success, or NULL if the
 *         font is invalid or the index is out of bounds.
 *
 * @note The returned pointer does not own the underlying memory.
 * @note The returned pointer remains valid only while the original
 *       font data remains accessible and unchanged.
 */
const uint8_t *font_get_glyph(const struct font *font, uint32_t index);
