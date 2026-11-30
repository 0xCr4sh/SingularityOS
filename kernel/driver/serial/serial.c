/**
 * @file serial.c
 * @brief Implements low-level serial communication through the COM1 UART port.
 *
 * @details Provides functionality for initializing the UART, transmitting
 *          individual characters, writing strings, and printing formatted
 *          diagnostic messages.
 *
 *          Communication with the UART is performed through x86 I/O ports
 *          using the IN and OUT instructions.
 *
 *          The implementation currently targets COM1 at I/O base address
 *          0x3F8 and configures it for 115200 baud, 8 data bits, no parity,
 *          and 1 stop bit (8N1).
 *
 * @note The serial interface uses polling rather than interrupts.
 * @note The UART must be initialized using serial_init() before transmission.
 *
 * @author Ridham
 * @date 2026-11-30
 */

#include <stdint.h>
#include <stdarg.h>

#include "serial.h"

#include <kernel/lib/string/stringfuncs.h>
#include <kernel/lib/format/format.h>

/**
 * @brief Base I/O port address of the first serial port (COM1).
 *
 * @details The UART exposes multiple registers through consecutive I/O port
 *          addresses starting at this base address.
 */
#define COM1 0x3F8

/**
 * @brief Writes an 8-bit value to an x86 I/O port.
 *
 * @details Uses the OUT instruction to transfer a byte from the CPU to the
 *          specified I/O port.
 *
 * @param port I/O port address.
 * @param value 8-bit value to write.
 */
static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

/**
 * @brief Reads an 8-bit value from an x86 I/O port.
 *
 * @details Uses the IN instruction to retrieve a byte from the specified
 *          I/O port.
 *
 * @param port I/O port address.
 *
 * @return The 8-bit value read from the port.
 */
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
    char buffer[2048];

    va_list args;
    va_start(args, format);

    vformat_string(buffer, sizeof(buffer), format, args);

    va_end(args);

    serial_write(buffer);
}