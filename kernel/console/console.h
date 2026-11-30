
/**
 * @file console.h
 * @brief Defines the kernel framebuffer console interface.
 *
 * @details Provides functions for initializing and managing a
 *          text-based console rendered directly onto the framebuffer.
 *
 *          Supports character and string output, formatted printing,
 *          cursor positioning, color configuration, and automatic
 *          line wrapping and scrolling.
 *
 *          Uses a font supplied by the bootloader to render glyphs
 *          and relies on the framebuffer subsystem for pixel access.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @note The console requires a valid framebuffer and successfully
 *       initialized font before text rendering can take place.
 *
 * @note Intended for early kernel output and debugging.
 *
 * @bug No known bugs.
 */

#pragma once

#include <stdint.h>
#include <boot/boot.h>
#include <kernel/defs.h>

/**
 * @brief Initializes the framebuffer console.
 *
 * @details Loads and validates the font module provided by the
 *          bootloader and stores the framebuffer dimensions required
 *          for text rendering, cursor positioning, and scrolling.
 *
 * @param boot Pointer to boot information containing framebuffer
 *             details and the font module.
 *
 * @return true if initialization succeeds, or false if font
 *         initialization fails.
 *
 * @warning The boot information and its framebuffer and font
 *          data must be valid.
 */
bool console_init(const struct boot_info *boot);

/**
 * @brief Writes a null-terminated string to the console.
 *
 * @details Renders ordinary characters using the current font and
 *          foreground/background colors.
 *
 *          Interprets the following special characters:
 *          - '\n': Moves the cursor to the beginning of the next line.
 *          - '\r': Moves the cursor to the beginning of the current line.
 *          - '\t': Advances the cursor by four character widths.
 *
 *          Automatically handles horizontal wrapping and vertical
 *          scrolling when the framebuffer boundaries are reached.
 *
 * @param str Pointer to the null-terminated string to print.
 *
 * @note If @p str is NULL or the font has not been initialized,
 *       the function returns without printing.
 */
void console_write(const char *str);

/**
 * @brief Prints formatted output to the framebuffer console.
 *
 * @details Formats the supplied arguments using the kernel's shared
 *          formatting implementation and transmits the resulting
 *          string through console_write().
 *
 *          Uses a temporary stack-allocated buffer to store the
 *          formatted output before transmission.
 *
 * @param format Null-terminated format string.
 * @param ... Arguments corresponding to the format specifiers.
 *
 * @warning Output is limited to a maximum of 2047 characters,
 *          excluding the null terminator.
 */
void console_printf(const char *format, ...);

/**
 * @brief Clears the framebuffer console.
 *
 * @details Clears the framebuffer using the framebuffer subsystem
 *          and resets the cursor position to the top-left corner.
 *
 * @note Does not modify the currently configured foreground or
 *       background colors.
 */
void console_clear(void);

/**
 * @brief Configures the console text colors.
 *
 * @details Changes the foreground and background colors used
 *          when rendering subsequent characters.
 *
 * @param foreground Color used for glyph pixels.
 * @param background Color used for background pixels.
 *
 * @note Colors must use the pixel format expected by the
 *       framebuffer implementation.
 */
void console_setcolor(uint32_t foreground, uint32_t background);

/**
 * @brief Writes a single character to the console.
 *
 * @details Interprets newline, carriage return, and tab characters.
 *          Ordinary characters are rendered as glyphs using the
 *          current font and configured colors.
 *
 *          Automatically handles cursor wrapping and framebuffer
 *          scrolling.
 *
 * @param c Character to write.
 *
 * @note Does nothing if the font has not been initialized.
 */
void console_putchar(char c);

/**
 * @brief Writes a string without interpreting special characters.
 *
 * @details Renders each character directly as a glyph and advances
 *          the cursor horizontally.
 *
 *          Unlike console_write(), newline, carriage return, and
 *          tab characters are not interpreted as control characters.
 *
 * @param str Pointer to the null-terminated string to print.
 *
 * @note Intended primarily for internal console operations, such
 *       as printing the string representation of an integer.
 *
 * @note Does nothing if @p str is NULL or the font is uninitialized.
 */
void console_rawprint(char *str);

/**
 * @brief Maintains the console cursor within framebuffer boundaries.
 *
 * @details Performs horizontal line wrapping and vertical scrolling.
 *
 *          Horizontal wrapping:
 *          Moves the cursor to the beginning of the next text row
 *          when another glyph would exceed the framebuffer width.
 *
 *          Vertical scrolling:
 *          Moves existing framebuffer contents upward by one font
 *          height when another complete text row would exceed the
 *          framebuffer height.
 *
 *          Clears the newly available rows at the bottom of the
 *          framebuffer to prepare for subsequent text rendering.
 *
 * @note Framebuffer pitch is measured in bytes per row and is used
 *       to calculate memory offsets and copy lengths.
 *
 * @note Requires a successfully initialized console and valid font.
 */
void console_use_scroll(void);
