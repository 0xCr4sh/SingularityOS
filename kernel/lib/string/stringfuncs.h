/**
 * @file stringfuncs.h
 * @brief Declares low-level string manipulation and conversion routines.
 *
 * @details Provides fundamental string operations without depending on
 *          the standard C library. Includes in-place string reversal,
 *          optimized string length calculation, and integer-to-string
 *          conversion routines.
 *
 * @note Intended for use in a freestanding kernel environment.
 *
 * @warning Callers are responsible for providing valid pointers and
 *          sufficiently sized destination buffers.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @bug No known bugs.
 */

#pragma once

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Reverses a character sequence in place.
 *
 * Reverses exactly @p size characters, starting from @p str.
 * Does not treat null terminators specially.
 *
 * @param str Pointer to the beginning of the character sequence.
 * @param size Number of characters to reverse.
 *
 * @note The caller must provide a valid buffer containing at least
 *       @p size characters.
 * @note Performs no dynamic memory allocation.
 */
void strrev(char* str, size_t size);

/**
 * @brief Calculates the length of a null-terminated string.
 *
 * Uses an optimized word-by-word reading algorithm to detect
 * null bytes, falling back to byte-wise scanning to determine
 * the exact string length.
 *
 * @param str Pointer to the null-terminated string.
 *
 * @return Number of characters preceding the null terminator.
 *
 * @warning The caller must provide a valid, null-terminated string.
 * @note The implementation is optimized for the target architecture
 *       and uses machine-word-sized memory reads.
 */
size_t strlen(const char* str);

/**
 * @brief Converts an unsigned 64-bit integer into a string.
 *
 * Converts @p value into its textual representation using the
 * specified number base.
 *
 * Supports bases from 2 (binary) through 16 (hexadecimal).
 * Alphabetic hexadecimal digits are represented in uppercase.
 *
 * @param value Integer value to convert.
 * @param buffer Destination character buffer.
 * @param base Number base, ranging from 2 to 16.
 *
 * @return Pointer to the resulting null-terminated string,
 *         or NULL if the base is invalid or the buffer is NULL.
 *
 * @note The destination buffer must contain at least 65 bytes
 *       to accommodate the maximum binary representation
 *       (64 digits and a null terminator).
 * @note The resulting string is written into the supplied buffer.
 */
char* uint64_to_string(uint64_t value, char* buffer, uint8_t base);

/**
 * @brief Converts a signed 64-bit integer into a string.
 *
 * Converts @p value into its textual representation using the
 * specified number base. Negative values are prefixed with
 * a minus sign.
 *
 * Supports bases from 2 (binary) through 16 (hexadecimal).
 * Alphabetic hexadecimal digits are represented in uppercase.
 *
 * Handles INT64_MIN without triggering signed integer overflow.
 *
 * @param value Signed integer value to convert.
 * @param buffer Destination character buffer.
 * @param base Number base, ranging from 2 to 16.
 *
 * @return Pointer to the beginning of the resulting string,
 *         or NULL if the base is invalid or the buffer is NULL.
 *
 * @note The destination buffer must contain at least 66 bytes
 *       to accommodate the maximum negative binary representation
 *       (minus sign, 64 digits, and null terminator).
 * @note The resulting string is written into the supplied buffer.
 */
char* int64_to_string(int64_t value, char* buffer, uint8_t base);
