/**
 * @file framebuffer.h
 * @brief Defines the framebuffer structure used for graphics output.
 *
 * @details Provides a representation of a linear framebuffer supplied by
 *          the bootloader or graphics subsystem. The structure stores the
 *          framebuffer's memory address, dimensions, pitch, and color depth.
 *
 * @author Ridham
 * @date 2026-10-29
 */

#pragma once

#include <stdint.h>

/**
 * @brief Describes a linear framebuffer.
 *
 * @details Contains the information required to access and interpret
 *          framebuffer memory.
 *
 *          The framebuffer is represented as a sequence of rows. Each row
 *          occupies `pitch` bytes, which may be larger than the number of
 *          bytes required to store the visible pixels in that row.
 *
 *          The framebuffer memory is volatile because it represents
 *          memory-mapped hardware that may be accessed outside the normal
 *          execution flow of the program.
 */
struct framebuffer
{
    /** @brief Base address of the framebuffer memory. */
    volatile uint8_t* address;

    /** @brief Framebuffer width in pixels. */
    uint64_t width;

    /** @brief Framebuffer height in pixels. */
    uint64_t height;

    /**
     * @brief Number of bytes between the beginning of consecutive rows.
     *
     * @details Also known as the framebuffer's row stride.
     */
    uint64_t pitch;

    /** @brief Number of bits used to represent each pixel. */
    uint16_t bpp;
};
