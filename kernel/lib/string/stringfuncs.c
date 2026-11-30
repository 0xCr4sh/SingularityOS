
/**
 * @file stringfuncs.c
 * @brief Implements low-level string manipulation and conversion routines.
 *
 * @details Provides implementations of fundamental string operations
 *          without relying on the standard C library.
 *
 *          Implements in-place character sequence reversal through
 *          strrev(), optimized null-terminated string length
 *          calculation through strlen(), and integer-to-string
 *          conversion for signed and unsigned 64-bit integers.
 *
 *          The string length implementation uses machine-word-sized
 *          reads and bitwise operations to accelerate null-byte
 *          detection.
 *
 *          Integer conversion supports bases 2 through 16 and
 *          handles the minimum signed 64-bit integer without
 *          triggering signed integer overflow.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @note These routines are intended for a freestanding kernel
 *       environment without standard library dependencies.
 *
 * @note No dynamic memory allocation is performed.
 *
 * @warning Callers are responsible for providing valid memory
 *          regions and sufficiently sized destination buffers.
 *
 * @bug No known bugs.
 */


#include "stringfuncs.h"
#include <stdint.h>


void strrev(char *str, size_t size) {
    // Safety check: Arrays with 0 or 1 elements do not need to be reversed
    if (size <= 1) return;

    // Initialize two pointers: one at the beginning, one at the last valid character
    char *start = str;
    char *end = str + size - 1;

    // Loop inward until the two pointers meet or cross in the middle
    while (start < end) {
        // Perform an in-place swap of the characters pointed to by start and end
        char temp = *start;
        *start = *end;
        *end = temp;

        // Move the markers closer to the center
        start++;
        end--;
    }
}

size_t strlen(const char* str)
{
    const char *s = str;

    // 1. Align the pointer to a word boundary (e.g., 4 or 8 bytes)
    // Checking byte-by-byte until aligned prevents unaligned memory access penalties
    while ((uintptr_t)s & (sizeof(uintptr_t) - 1)) {
        if (*s == '\0') {
            return s - str;
        }
        s++;
    }

    // 2. Read word-by-word (4 or 8 bytes at a time)
    const uintptr_t *word_ptr = (const uintptr_t *)s;
    while (1) {
        uintptr_t word = *word_ptr;

        // Bitwise magic: Checks if any byte in the word is zero
        // This is a famous bit-hack algorithm used in glibc
        if ((word - 0x0101010101010101ULL) & ~word & 0x8080808080808080ULL) {
            // Found a zero byte inside this word! 
            // Fall back to byte-by-byte just for this final word to locate the exact '\0'
            s = (const char *)word_ptr;
            while (*s != '\0') {
                s++;
            }
            return s - str;
        }
        word_ptr++;
    }
}

/**
 * @brief Converts an unsigned 64-bit integer into a string.
 */
char* uint64_to_string(uint64_t value, char *buffer, uint8_t base)
{
    static const char digits[] = "0123456789ABCDEF";

    if (base < 2 || base > 16 || !buffer)
    {
        return NULL;
    }

    if (value == 0)
    {
        buffer[0] = '0';
        buffer[1] = '\0';
        return buffer;
    }

    int i = 0;
    while (value > 0)
    {
        buffer[i] = digits[value % base];
        value /= base;
        i++;
    }

    strrev(buffer, i);

    buffer[i] = '\0';

    return buffer;
}

/**
 * @brief Converts an signed 64-bit integer into a string.
 */

char* int64_to_string(int64_t value, char *buffer, uint8_t base)
{
    if (base < 2 || base > 16 || !buffer)
    {
        return NULL;
    }

    if (value == 0)
    {
        buffer[0] = '0';
        buffer[1] = '\0';
        return buffer;
    }
    if (value < 0)
    {
        *buffer++ = '-';

        
        /*
         * Avoid signed integer overflow when value == INT64_MIN.
         *
         * Converting to unsigned allows us to represent the
         * magnitude of INT64_MIN, which cannot fit in int64_t.
         */
        uint64_t magnitude = (uint64_t)(-(value + 1)) + 1;

        return uint64_to_string(magnitude, buffer, base) - 1;
    }
    return uint64_to_string(value, buffer, base);
}