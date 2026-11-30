/**
 * @file format.h
 * @brief Declares the kernel's lightweight formatted string interface.
 *
 * @details Provides printf-style string formatting without relying
 *          on the standard C library's formatting implementation.
 *
 *          Supports signed and unsigned integer formatting in decimal,
 *          octal, and hexadecimal bases, pointer formatting, character
 *          and string formatting, and literal percent characters.
 *
 *          Both variadic and va_list-based interfaces are provided,
 *          allowing formatted output to be reused by other kernel
 *          subsystems.
 *
 * @author ridham
 * @date 2026-11-30
 *
 * @note The formatter writes into caller-provided buffers and does
 *       not perform dynamic memory allocation.
 *
 * @note Formatting behavior follows the snprintf-style convention
 *       for buffer sizing and return values.
 *
 * @bug No known bugs.
 */

#pragma once

#include <stdarg.h>
#include <stddef.h>

/**
 * @brief Formats a string using an existing variadic argument list.
 *
 * @details Processes the supplied format string and writes the
 *          resulting output into the destination buffer.
 *
 *          Uses a copy of the supplied va_list, leaving the
 *          caller responsible for managing the original list.
 *
 * @param buffer      Destination buffer for the formatted output.
 * @param buffer_size Size of the destination buffer in bytes.
 * @param format      Null-terminated format string.
 * @param args        Existing variadic argument list.
 *
 * @return Number of characters that would have been written,
 *         excluding the null terminator.
 *
 *         Returns -1 if the format string is NULL or if the
 *         destination buffer is NULL while buffer_size is nonzero.
 *
 * @note The output is null-terminated whenever buffer_size > 0
 *       and the arguments are valid.
 *
 * @note A return value greater than or equal to buffer_size
 *       indicates that the output was truncated.
 *
 * @warning The argument types must match their corresponding
 *          format specifiers.
 */
int vformat_string(
    char *buffer,
    size_t buffer_size,
    const char *format,
    va_list args
);

/**
 * @brief Formats a string using variadic arguments.
 *
 * @details Provides a printf-style interface that formats the
 *          supplied arguments into a caller-provided buffer.
 *
 *          Internally creates a va_list and forwards the formatting
 *          operation to vformat_string().
 *
 *          Supported format specifiers:
 *
 *          | Specifier | Description |
 *          |-----------|-------------|
 *          | %d        | Signed decimal integer |
 *          | %u        | Unsigned decimal integer |
 *          | %o        | Unsigned octal integer |
 *          | %x        | Unsigned hexadecimal integer |
 *          | %ld       | Signed long integer |
 *          | %lu       | Unsigned long integer |
 *          | %lo       | Unsigned long octal integer |
 *          | %lx       | Unsigned long hexadecimal integer |
 *          | %lld      | Signed long long integer |
 *          | %llu      | Unsigned long long integer |
 *          | %llo      | Unsigned long long octal integer |
 *          | %llx      | Unsigned long long hexadecimal integer |
 *          | %p        | Pointer address in hexadecimal |
 *          | %c        | Character |
 *          | %s        | Null-terminated string |
 *          | %%        | Literal percent character |
 *
 * @param buffer      Destination buffer for the formatted output.
 * @param buffer_size Size of the destination buffer in bytes.
 * @param format      Null-terminated format string.
 * @param ...         Arguments corresponding to the format specifiers.
 *
 * @return Number of characters that would have been written,
 *         excluding the null terminator.
 *
 *         Returns -1 if the format string is NULL or if the
 *         destination buffer is NULL while buffer_size is nonzero.
 *
 * @note The output is always null-terminated when buffer_size > 0
 *       and the arguments are valid.
 *
 * @note A return value greater than or equal to buffer_size
 *       indicates truncation.
 *
 * @warning The argument types must match their corresponding
 *          format specifiers.
 */
int format_string(
    char *buffer,
    size_t buffer_size,
    const char *format,
    ...
);
