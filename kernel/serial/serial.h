#pragma once

void serial_init(void);
void serial_putchar(char c);
void serial_write(const char *s);
void serial_rawprint(const char *s);
void serial_printf(const char* format, ...);