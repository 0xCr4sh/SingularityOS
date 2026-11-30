/**
 * @file serial.h
 * @brief Provides serial port initialization and output functionality.
 *
 * @details Implements a basic serial communication interface for the kernel,
 *          allowing diagnostic messages and formatted output to be sent
 *          through a UART serial port.
 *
 *          The implementation currently uses COM1 as its serial port.
 *
 * @note The serial port must be initialized using serial_init() before
 *       attempting to transmit data.
 *
 * @author Ridham
 * @date 2026-10-26
 */

#pragma once

/**
 * @brief Initializes the COM1 UART serial port.
 *
 * @details Configures the UART registers in the following order:
 *
 *          - Disables UART interrupts.
 *          - Enables the Divisor Latch Access Bit (DLAB).
 *          - Sets the baud rate divisor to 1 (115200 baud).
 *          - Configures the UART for 8N1 communication.
 *          - Enables and clears the transmit and receive FIFOs.
 *          - Enables the modem control signals required for operation.
 *
 * @note This function does not configure interrupt handlers or enable
 *       UART interrupts.
 */
void serial_init(void);

/**
 * @brief Transmits a single character through COM1.
 *
 * @details Polls the UART Line Status Register (LSR) until the Transmitter
 *          Holding Register Empty (THRE) bit becomes set. Once the UART
 *          can accept another byte, the character is written to its
 *          transmit data register.
 *
 *          The CPU executes PAUSE while waiting to reduce contention
 *          during the polling loop.
 *
 * @param c Character to transmit.
 *
 * @note This function blocks until the transmitter is ready.
 */
void serial_putchar(char c);

/**
 * @brief Transmits a null-terminated string through COM1.
 *
 * @details Iterates through the supplied string and transmits each
 *          character individually.
 *
 *          Automatically inserts a carriage return ('\r') before
 *          every newline ('\n') to provide conventional serial
 *          terminal line endings (CRLF).
 *
 * @param s Null-terminated string to transmit.
 *
 * @note Does nothing if the supplied string is NULL.
 */
void serial_write(const char *s);

/**
 * @brief Transmits a string literally through COM1.
 *
 * @details Sends each character exactly as it appears in the supplied
 *          string. Unlike serial_write(), this function does not insert
 *          carriage returns before newline characters.
 *
 *          Useful for transmitting preformatted strings or output
 *          that already contains the desired line endings.
 *
 * @param s Null-terminated string to transmit.
 *
 * @note Does nothing if the supplied string is NULL.
 */
void serial_rawprint(const char *s);

/**
 * @brief Transmits a formatted string through COM1.
 *
 * @details Formats the supplied arguments using the kernel's shared
 *          formatting implementation and transmits the resulting
 *          string through serial_write().
 *
 *          Uses a temporary stack-allocated buffer to store the
 *          formatted output before transmission.
 *
 * @param format Format string containing supported format specifiers.
 * @param ... Arguments corresponding to the format specifiers.
 *
 * @note The temporary output buffer has a capacity of 2048 bytes,
 *       including the null terminator.
 * @note Output exceeding the buffer capacity will be truncated.
 * @note The serial port must be initialized before calling this function.
 */
void serial_printf(const char* format, ...);