#pragma once
#include <stdint.h>
#include <stddef.h>

struct font {
    const uint8_t *data;
    size_t size;

    uint32_t width;
    uint32_t height;
    uint32_t glyph_count;
    uint32_t bytes_per_glyph;
    size_t glyph_data_offset;
};