/**
 * @file io.h
 * @brief Low-level x86 port I/O routines.
 *
 * Provides inline wrappers around the x86 `inb` and `outb` instructions
 * for reading from and writing to hardware I/O ports.
 */

#pragma once

#include <stdint.h>

/**
 * @brief Reads one byte from an x86 I/O port.
 *
 * Executes the `inb` instruction to fetch an 8-bit value from the
 * specified hardware port address.
 *
 * @param[in] port The 16-bit I/O port address to read from.
 * @return The 8-bit byte read from the specified port.
 */
static inline uint8_t inb(uint16_t port)
{
    uint8_t value;

    __asm__ volatile (
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    return value;
}

/**
 * @brief Writes one byte to an x86 I/O port.
 *
 * Executes the `outb` instruction to send an 8-bit value to the
 * specified hardware port address.
 *
 * @param[in] port  The 16-bit I/O port address to write to.
 * @param[in] value The 8-bit byte to transmit to the port.
 */
static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile (
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}
