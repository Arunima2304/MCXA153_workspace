#include <stdint.h>
#include "fsl_device_registers.h"
#include "uart.h"

/* UART initialization */
void uart_init(void)
{
    /* UART register configuration goes here */
}

/* UART transmission */
void uart_print(const char *str)
{
    while (*str)
    {
        /* UART transmit register handling goes here */
        str++;
    }
}