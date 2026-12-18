#ifndef UART_H
#define UART_H

#include <stdint.h>

int uart_init(uint32_t source_clock_hz, uint32_t baud_rate);
void uart_putc(char c);
void uart_print(const char *str);

#endif
