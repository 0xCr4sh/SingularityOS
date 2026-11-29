#include <stdint.h>
#include <stdarg.h>
#include "serial.h"
#include <kernel/string/stringfuncs.h>
#include <kernel/defs.h>

#define COM1 0x3F8

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a" (value) : "Nd"(port));
    return value;
}

void serial_init(void)
{
    outb(COM1 + 1, 0x00); // Disable interrupts
    outb(COM1 + 3, 0x80); // Enable divisor latch
    outb(COM1 + 0, 0x01); // Baud divisor low byte: 115200
    outb(COM1 + 1, 0x00); // Baud divisor high byte
    outb(COM1 + 3, 0x03); // 8 data bits, no parity, one stop bit
    outb(COM1 + 2, 0xC7); // Enable and clear FIFO
    outb(COM1 + 4, 0x0B); // Enable transmission, RTS, DTR
}

void serial_putchar(char c)
{
    // Wait until the transmitter can accept a byte.
    while ((inb(COM1 + 5) & 0x20) == 0) {
        __asm__ volatile ("pause");
    }

    outb(COM1, (uint8_t)c);
}

void serial_write(const char *s)
{
    if (!s)
        return;

    while (*s != '\0') {
        if (*s == '\n') {
            serial_putchar('\r');
        }
        serial_putchar(*s++);
    }
}

/*
 * Prints a string literally, one character at a time.
 * Unlike serial_write(), this function does not add carriage returns (\r)
 * for newlines. It is useful for raw pre-formatted strings or integer conversions.
 */
void serial_rawprint(const char *s)
{
    if (!s)
        return;

    while (*s != '\0') {
        serial_putchar(*s++);
    }
}

void serial_printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    for (const char* traverse = format; *traverse != '\0'; traverse++)
    {
        if (__builtin_expect(*traverse != '%', 1))
        {
            if (*traverse == '\n') {
                serial_putchar('\r');
            }
            serial_putchar(*traverse);
            continue; 
        }

        traverse++;

        if (*traverse == '\0') {
            serial_putchar('%');
            break; 
        }

        /* Unified macro matching the console implementation with a fixed 32-byte buffer array */
        #define PRINT_NUM(type, is_signed, base) do { \
            type num = va_arg(args, type); \
            char buffer[32]; \
            if (is_signed) int64_to_string((int64_t)num, buffer, base); \
            else uint64_to_string((uint64_t)num, buffer, base); \
            serial_rawprint(buffer); \
        } while(0)

        switch (*traverse)
        {
        case 'd':
            PRINT_NUM(int, true, 10);
            break;

        case 'u':
            PRINT_NUM(unsigned int, false, 10);
            break;

        case 'o':
            PRINT_NUM(unsigned int, false, 8);
            break;

        case 'x':
            PRINT_NUM(unsigned int, false, 16);
            break;

        case 'l':
            traverse++; /* Consume the first 'l' to see what follows */
            
            if (*traverse == 'l')
            {
                traverse++; /* Consume the second 'l' */
                if (*traverse == 'd')
                {
                    PRINT_NUM(long long int, true, 10);
                }
                else if (*traverse == 'u')
                {
                    PRINT_NUM(unsigned long long int, false, 10);
                }
                else if (*traverse == 'o')
                {
                    PRINT_NUM(unsigned long long int, false, 8);
                }
                else if (*traverse == 'x')
                {
                    PRINT_NUM(unsigned long long int, false, 16);
                }
                else if (*traverse == '\0')
                {
                    traverse--;
                    break;
                }
                else
                {
                    serial_putchar('%');
                    serial_putchar('l');
                    serial_putchar('l');
                    serial_putchar(*traverse);
                }
            }
            else if (*traverse == 'd')
            {
                PRINT_NUM(long int, true, 10);
            }
            else if (*traverse == 'u')
            {
                PRINT_NUM(unsigned long int, false, 10);
            }
            else if (*traverse == 'o')
            {
                PRINT_NUM(unsigned long int, false, 8);
            }
            else if (*traverse == 'x')
            {
                PRINT_NUM(unsigned long int, false, 16);
            }
            else if (*traverse == '\0')
            {
                traverse--;
                break;
            }
            else
            {
                serial_putchar('%');
                serial_putchar('l');
                serial_putchar(*traverse);
            }
            break;

        case 'p':
            {
                void *ptr = va_arg(args, void *);
                serial_rawprint("0x");
                
                char buffer[32];
                uint64_to_string((uint64_t)(uintptr_t)ptr, buffer, 16);
                serial_rawprint(buffer);
                break;
            }

        case 'c':
            /* Variadic char arguments are promoted to int. */
            {
                char c = (char)va_arg(args, int);
                if (c == '\n') {
                    serial_putchar('\r');
                }
                serial_putchar(c);
                break;
            }

        case 's':
            {
                const char* str = va_arg(args, const char*);
                serial_write(str ? str : "(null)");
                break;
            }
            
        case '%':
            serial_putchar('%');
            break;

        default:
            serial_putchar('%');
            serial_putchar(*traverse);
            break;
        }
        
        #undef PRINT_NUM
    }

    va_end(args);
}
