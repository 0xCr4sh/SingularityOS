/**
 * @file framebuffer.h
 * @brief Public interface for framebuffer operations.
 *
 * Provides functions for initializing the framebuffer, drawing pixels,
 * clearing the screen, and retrieving framebuffer properties.
 */

#pragma once

#include <stdint.h>
#include <boot/framebuffer.h>
#include <kernel/defs.h>

/**
 * @brief Initializes the framebuffer used by the kernel.
 *
 * Validates the framebuffer pointer, memory address, pixel format,
 * and pitch before registering it for subsequent framebuffer operations.
 *
 * @param fb Pointer to the framebuffer structure supplied by the bootloader.
 *
 * @return true if initialization succeeds, or false if validation fails.
 *
 * @note This implementation supports only 32-bits-per-pixel framebuffers.
 * @note The framebuffer structure and its backing memory must remain valid
 *       for as long as the framebuffer is in use.
 */
bool framebuffer_inject(volatile struct framebuffer *fb);

/**
 * @brief Writes a pixel to the framebuffer.
 *
 * Writes the specified color at the given pixel coordinates.
 * Coordinates outside the framebuffer boundaries are ignored.
 *
 * @param x Horizontal pixel coordinate, starting at zero.
 * @param y Vertical pixel coordinate, starting at zero.
 * @param color 32-bit pixel color in the format expected by the framebuffer.
 */
void framebuffer_putpixel(uint64_t x, uint64_t y, uint32_t color);

/**
 * @brief Clears the framebuffer using the specified color.
 *
 * Fills the framebuffer with the specified pixel color.
 *
 * @param color 32-bit pixel color in the format expected by the framebuffer.
 *
 * @note Requires a successfully initialized framebuffer.
 */
void framebuffer_clear(uint32_t color);

/**
 * @brief Retrieves the framebuffer width.
 *
 * @return Framebuffer width in pixels, or 0 if the framebuffer
 *         has not been initialized.
 */
uint64_t get_framebuffer_width(void);

/**
 * @brief Retrieves the framebuffer height.
 *
 * @return Framebuffer height in pixels, or 0 if the framebuffer
 *         has not been initialized.
 */
uint64_t get_framebuffer_height(void);

/**
 * @brief Retrieves the framebuffer color depth.
 *
 * @return Bits per pixel, or 0 if the framebuffer has not been initialized.
 */
uint64_t get_framebuffer_bpp(void);

/**
 * @brief Retrieves the framebuffer pitch.
 *
 * The pitch is the number of bytes between the beginning of
 * consecutive framebuffer scanlines.
 *
 * @return Framebuffer pitch in bytes, or 0 if the framebuffer
 *         has not been initialized.
 */
uint64_t get_framebuffer_pitch(void);

/**
 * @brief Retrieves the framebuffer memory address.
 *
 * @return Pointer to the framebuffer memory, or NULL if the
 *         framebuffer has not been initialized.
 *
 * @warning The returned pointer refers to framebuffer memory and must
 *          be used according to the framebuffer's pixel format and pitch.
 */
volatile uint8_t *get_framebuffer_address(void);

/**
 * @brief Retrieves the registered framebuffer structure.
 *
 * Returns a read-only view of the framebuffer metadata.
 *
 * @return Pointer to the registered framebuffer structure, or NULL
 *         if the framebuffer has not been initialized.
 */
volatile const struct framebuffer *get_framebuffer_struct(void);