
/**
 * @file font.c
 * @brief Implements PSF2 bitmap font loading and glyph access.
 *
 * @details Provides implementations for parsing, validating, and
 *          accessing PSF2 (PC Screen Font version 2) bitmap fonts.
 *
 *          The font initialization routine validates the PSF2 magic
 *          number, header metadata, font dimensions, glyph count,
 *          glyph storage requirements, and available font data before
 *          initializing the font structure.
 *
 *          Individual glyphs are accessed through font_get_glyph(),
 *          which calculates the corresponding bitmap address using
 *          the font's glyph data offset and bytes-per-glyph metadata.
 *
 *          Font data is accessed directly from the original memory
 *          region without copying or dynamically allocating memory.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @note This implementation supports the PSF2 font format.
 *
 * @note Font data must remain accessible and unchanged while the
 *       initialized font structure is in use.
 *
 * @warning Callers are responsible for ensuring that the supplied
 *          font data resides in a valid memory region.
 *
 * @bug No known bugs.
 */


#include "font.h"

struct psf2_header
{
    uint8_t magic[4];
    uint32_t version;
    uint32_t header_size;
    uint32_t flags;
    uint32_t glyph_count;
    uint32_t bytes_per_glyph;
    uint32_t height;
    uint32_t width;
};

bool font_init(struct font *font, const void *data, size_t size)
{
    if (!font || !data ||
        size < sizeof(struct psf2_header))
        return false;

    const uint8_t *bytes = data;

    // PSF2 magic: 0x864AB572, stored little-endian.
    if (bytes[0] != 0x72 ||
        bytes[1] != 0xB5 ||
        bytes[2] != 0x4A ||
        bytes[3] != 0x86)
        return false;

    const struct psf2_header *header = data;

    if (header->header_size < sizeof(*header) ||
        header->header_size > size ||
        header->width == 0 ||
        header->height == 0 ||
        header->glyph_count == 0)
        return false;

    // Each glyph stores one bit per pixel, rounded up to bytes.
    uint64_t minimum_row_bytes =
        ((uint64_t)header->width + 7) / 8;

    uint64_t minimum_glyph_size =
        minimum_row_bytes * header->height;

    if (minimum_glyph_size > header->bytes_per_glyph ||
        header->bytes_per_glyph == 0)
        return false;

    uint64_t glyph_data_size =
        (uint64_t)header->glyph_count *
        header->bytes_per_glyph;

    if (glyph_data_size > size - header->header_size)
        return false;

    font->data = bytes;
    font->size = size;
    font->width = header->width;
    font->height = header->height;
    font->glyph_count = header->glyph_count;
    font->bytes_per_glyph = header->bytes_per_glyph;
    font->glyph_data_offset = header->header_size;

    return true;
}

const uint8_t *font_get_glyph(const struct font *font, uint32_t index)
{
    if (!font || !font->data ||
        index >= font->glyph_count)
        return 0;

    return font->data + font->glyph_data_offset + (size_t)index * font->bytes_per_glyph;
}