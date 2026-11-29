#include <stdint.h>
#include <stddef.h>
#include <boot/font.h>
#include <kernel/defs.h>

/**
 * @brief Parses and validates font data.
 *
 * Validates the font header, magic number, dimensions, glyph metadata,
 * and available glyph data before initializing the font structure.
 *
 * @param font Pointer to the font structure to initialize.
 * @param data Pointer to the raw font file data.
 * @param size Size of the font data in bytes.
 *
 * @return true if the font data is valid and initialization succeeds,
 *         or false if validation or initialization fails.
 */
bool font_init(struct font *font, const void *data, size_t size);

/**
 * @brief Retrieves the bitmap data for a glyph by index.
 *
 * Returns a pointer to the selected glyph's bitmap within the
 * original font data. The returned pointer does not own the memory.
 *
 * @param font Pointer to an initialized font structure.
 * @param index Zero-based index of the glyph to retrieve.
 *
 * @return Pointer to the glyph bitmap on success, or NULL if the
 *         font is invalid or the index is out of bounds.
 *
 * @note The returned pointer remains valid only while the underlying
 *       font data remains accessible and unchanged.
 */
const uint8_t *font_get_glyph(const struct font *font, uint32_t index);