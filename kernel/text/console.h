#pragma once
#include <boot/boot.h>
#include <kernel/defs.h>

/**
 * @brief Initializes the console using bootloader-provided information.
 *
 * Loads and validates the font module and stores the framebuffer
 * dimensions required for text rendering and scrolling.
 *
 * @param boot Pointer to the boot information containing framebuffer
 *             details and the font module.
 *
 * @return true if initialization succeeds, or false if font initialization fails.
 */
bool console_init(const struct boot_info *boot);

/**
 * @brief Writes a null-terminated string to the console.
 *
 * Renders ordinary characters and interprets special characters:
 * - '\n': Moves the cursor to the beginning of the next line.
 * - '\r': Moves the cursor to the beginning of the current line.
 * - '\t': Advances the cursor by four character widths.
 *
 * Automatically wraps and scrolls text when necessary.
 *
 * @param str Pointer to the null-terminated string to print.
 *
 * @note If @p str is NULL or the font has not been initialized,
 *       the function returns without printing.
 */
void console_write(const char *str);

/**
 * @brief Prints formatted output to the console.
 *
 * Supports the following format specifiers:
 * - %d: Integer.
 * - %c: Character.
 * - %s: Null-terminated string.
 * - %%: Literal percent sign.
 *
 * Unsupported format specifiers are printed literally.
 *
 * @param format Null-terminated format string.
 * @param ... Arguments corresponding to the format specifiers.
 */
void console_printf(const char *format, ...);

/**
 * @brief Clears the framebuffer and resets the console cursor.
 *
 * Sets the cursor position to the top-left corner of the framebuffer.
 */
void console_clear(void);

/**
 * @brief Sets the foreground and background text colors.
 *
 * Colors must use the pixel format expected by the framebuffer
 * implementation.
 *
 * @param foreground Color used to render glyph pixels.
 * @param background Color used to render background pixels.
 */
void console_setcolor(uint32_t foreground, uint32_t background);

/**
 * @brief Writes a single character to the console.
 *
 * Interprets newline, carriage return, and tab characters.
 * Ordinary characters are rendered using the current font and colors.
 * Handles cursor wrapping and framebuffer scrolling.
 *
 * @param c Character to write.
 */
void console_putchar(char c);

/**
 * @brief Writes a string without interpreting special characters.
 *
 * Renders each character as a glyph and advances the cursor.
 * Unlike console_write(), newline, carriage return, and tab characters
 * are not handled specially.
 *
 * @param str Pointer to the null-terminated string to print.
 *
 * @note Intended primarily for internal console operations, such as
 *       printing the string representation of an integer.
 */
void console_rawprint(char *str);

/**
 * @brief Keeps the console cursor within the framebuffer boundaries.
 *
 * Wraps the cursor to the next text line when another glyph would
 * exceed the framebuffer width.
 *
 * If the next text row would exceed the framebuffer height, moves
 * the framebuffer contents upward by one font height and clears
 * the newly available rows at the bottom.
 *
 * @note The framebuffer pitch is measured in bytes per row.
 * @note Requires a successfully initialized console and valid font.
 */
void console_use_scroll(void);