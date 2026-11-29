#pragma once
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Reverses a character sequence in place.
 *
 * Reverses exactly `size` characters, starting from `str`.
 * Does not treat null terminators specially.
 *
 * @param str Pointer to the beginning of the character sequence.
 * @param size Number of characters to reverse.
 *
 * @note The caller is responsible for providing a valid buffer
 *       containing at least `size` characters.
 */
void strrev(char* str, size_t size);

/**
 * Calculates the length of a null-terminated string using an optimized 
 * word-by-word reading algorithm.
 *
 * @param str Pointer to the null-terminated string.
 * @return    The number of characters in the string, excluding the null terminator.
 */
size_t strlen(char* str);


/**
 * @brief Converts an unsigned 64-bit integer into a string.
 *
 * Supports bases from 2 to 16.
 *
 * @param value The integer to convert.
 * @param buffer Destination character buffer.
 * @param base Number base (2-16).
 *
 * @return Pointer to the resulting string, or NULL for an invalid base.
 *
 * @note The buffer must have at least 66 bytes:
 *       64 binary digits + null terminator.
 */
char* uint64_to_string(uint64_t value, char *buffer, uint8_t base);


/**
 * Converts a signed 64-bit integer into a string.
 *
 * @param value       The integer to convert.
 * @param buffer      Destination character buffer.
 * @param base        Number base (2-16).
 * 
 * @return            Pointer to the resulting string, or NULL for an invalid base.
 *
 * @note The buffer must have at least 65 bytes:
 *       64 binary digits + null terminator + negative sign(if value < 0).
 */
char* int64_to_string(int64_t value, char *buffer, uint8_t base);