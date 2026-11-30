/**
 * @file format.c
 * @brief Implements the kernel's lightweight formatted string formatter.
 *
 * @details Implements printf-style string formatting without depending
 *          on the standard C library's formatting functions.
 *
 *          Provides support for signed and unsigned integer conversion,
 *          decimal, octal and hexadecimal representations, pointer
 *          formatting, character and string output, and escaped
 *          percent characters.
 *
 *          Uses an internal output state to track both the number
 *          of characters actually written and the total number of
 *          characters required, allowing bounded output and
 *          snprintf-style truncation reporting.
 *
 *          Integer conversion is performed manually without dynamic
 *          memory allocation. The implementation also handles signed
 *          integer minimum values without directly negating them.
 *
 *          Exposes both variadic and va_list-based formatting
 *          interfaces for use throughout the kernel.
 *
 * @author ridham
 * @date 2026-11-30
 *
 * @note The formatter operates entirely on caller-provided buffers.
 *
 * @note The va_list-based implementation uses va_copy() to avoid
 *       consuming the caller's original argument list.
 *
 * @warning Unsupported format specifiers are preserved literally
 *          rather than interpreted.
 *
 * @bug No known bugs.
 */


#include "format.h"

#include <stdint.h>
#include <limits.h>

/**
 * @brief Tracks the output state while formatting.
 */
struct format_output {
    char *buffer;
    size_t buffer_size;

    size_t written;
    size_t required;
};

/**
 * @brief Appends one character to the output.
 *
 * Even when the buffer is full, required is incremented.
 * This allows us to calculate the full output length.
 */
static void append_char(struct format_output *out, char c)
{
    if (out->buffer_size > 0 &&
        out->written < out->buffer_size - 1)
    {
        out->buffer[out->written++] = c;
    }

    if (out->required < SIZE_MAX)
        out->required++;
}

/**
 * @brief Appends a null-terminated string to the output.
 */
static void append_string(struct format_output *out, const char *str)
{
    if (!str)
        str = "(null)";

    while (*str)
        append_char(out, *str++);
}

/**
 * @brief Converts an unsigned integer into a string.
 *
 * @param value Number to convert.
 * @param base Numeric base (8, 10, or 16).
 * @param buffer Destination conversion buffer.
 * @return Pointer to the beginning of the converted string.
 */
static char *uint_to_string(uint64_t value, unsigned int base, char *buffer)
{
    static const char digits[] = "0123456789abcdef";

    char temp[65];
    size_t i = 0;

    do {
        temp[i++] = digits[value % base];
        value /= base;
    } while (value != 0);

    size_t j = 0;

    while (i > 0)
        buffer[j++] = temp[--i];

    buffer[j] = '\0';

    return buffer;
}

/**
 * @brief Formats an integer and appends it to the output.
 */
static void append_number(
    struct format_output *out,
    uint64_t value,
    unsigned int base,
    int negative
)
{
    char temp[66];

    uint_to_string(value, base, temp);

    if (negative)
        append_char(out, '-');

    append_string(out, temp);
}

/**
 * @brief Formats a string using an existing argument list.
 */
int vformat_string(
    char *buffer,
    size_t buffer_size,
    const char *format,
    va_list args
)
{
    if (!format || (buffer_size > 0 && !buffer))
        return -1;

    struct format_output out = {
        .buffer = buffer,
        .buffer_size = buffer_size,
        .written = 0,
        .required = 0
    };

    /*
     * Work with a copy of the argument list.
     * The caller remains responsible for its own va_end().
     */
    va_list copy;
    va_copy(copy, args);

    while (*format)
    {
        if (*format != '%')
        {
            append_char(&out, *format++);
            continue;
        }

        format++; // Skip '%'.

        if (*format == '\0')
        {
            append_char(&out, '%');
            break;
        }

        if (*format == '%')
        {
            append_char(&out, '%');
            format++;
            continue;
        }

        /*
         * Determine the length modifier:
         *
         * 0 = normal
         * 1 = long
         * 2 = long long
         */
        int length = 0;

        if (*format == 'l')
        {
            length = 1;
            format++;

            if (*format == 'l')
            {
                length = 2;
                format++;
            }
        }

        switch (*format)
        {
            case 'd':
            {
                int64_t value;

                if (length == 2)
                    value = va_arg(copy, long long);
                else if (length == 1)
                    value = va_arg(copy, long);
                else
                    value = va_arg(copy, int);

                int negative = value < 0;

                /*
                 * Avoid negating INT64_MIN directly,
                 * since that would overflow.
                 */
                uint64_t magnitude = negative
                    ? (uint64_t)(-(value + 1)) + 1
                    : (uint64_t)value;

                append_number(&out, magnitude, 10, negative);
                break;
            }

            case 'u':
            case 'o':
            case 'x':
            {
                uint64_t value;

                if (length == 2)
                    value = va_arg(copy, unsigned long long);
                else if (length == 1)
                    value = va_arg(copy, unsigned long);
                else
                    value = va_arg(copy, unsigned int);

                unsigned int base = 10;

                if (*format == 'o')
                    base = 8;
                else if (*format == 'x')
                    base = 16;

                append_number(&out, value, base, 0);
                break;
            }

            case 'p':
            {
                uintptr_t value = (uintptr_t)va_arg(copy, void *);

                append_string(&out, "0x");
                append_number(&out, value, 16, 0);
                break;
            }

            case 'c':
            {
                append_char(&out, (char)va_arg(copy, int));
                break;
            }

            case 's':
            {
                const char *str = va_arg(copy, const char *);
                append_string(&out, str);
                break;
            }

            default:
            {
                /*
                 * Unknown format specifier.
                 * Preserve it literally instead of silently
                 * discarding it.
                 */
                append_char(&out, '%');

                if (length == 1)
                    append_char(&out, 'l');
                else if (length == 2)
                {
                    append_char(&out, 'l');
                    append_char(&out, 'l');
                }

                append_char(&out, *format);
                break;
            }
        }

        if (*format)
            format++;
    }

    va_end(copy);

    // Null-terminate whenever the buffer has space.
    if (buffer_size > 0)
        buffer[out.written] = '\0';

    // snprintf-style return value.
    return out.required > INT_MAX ? INT_MAX : (int)out.required;
}

/**
 * @brief Variadic wrapper around vformat_string().
 */
int format_string(
    char *buffer,
    size_t buffer_size,
    const char *format,
    ...
)
{
    va_list args;

    va_start(args, format);

    int result = vformat_string(
        buffer,
        buffer_size,
        format,
        args
    );

    va_end(args);

    return result;
}