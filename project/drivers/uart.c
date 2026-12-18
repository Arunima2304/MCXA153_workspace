#include <stdint.h>
#include "fsl_device_registers.h"
#include "uart.h"

/*
 * LPUART0 register-level driver.
 *
 * Assumptions:
 * - LPUART0 peripheral clock is already enabled.
 * - TX pin is already configured for LPUART0.
 * - source_clock_hz is the actual LPUART0 clock.
 */

#define UART_INSTANCE       LPUART0

#define UART_DEFAULT_OSR    16U

int uart_init(uint32_t source_clock_hz, uint32_t baud_rate)
{
    uint32_t sbr;

    if ((source_clock_hz == 0U) || (baud_rate == 0U))
    {
        return -1;
    }

    /*
     * Disable transmitter and receiver before configuration.
     */
    UART_INSTANCE->CTRL &= ~(LPUART_CTRL_TE_MASK |
                             LPUART_CTRL_RE_MASK);

    /*
     * Configure baud rate:
     * Baud = source clock / (OSR * SBR)
     *
     * OSR field stores OSR - 1.
     */
    sbr = source_clock_hz / (UART_DEFAULT_OSR * baud_rate);

    if ((sbr == 0U) || (sbr > 0x1FFFU))
    {
        return -1;
    }

    UART_INSTANCE->BAUD =
        LPUART_BAUD_OSR(UART_DEFAULT_OSR - 1U) |
        LPUART_BAUD_SBR(sbr);

    /*
     * Enable transmitter.
     */
    UART_INSTANCE->CTRL |= LPUART_CTRL_TE_MASK;

    return 0;
}

void uart_putc(char c)
{
    /*
     * Wait until transmit data register is empty.
     */
    while ((UART_INSTANCE->STAT & LPUART_STAT_TDRE_MASK) == 0U)
    {
    }

    /*
     * Write character to transmit data register.
     */
    UART_INSTANCE->DATA = (uint32_t)(uint8_t)c;
}

void uart_print(const char *str)
{
    if (str == 0)
    {
        return;
    }

    while (*str != '\0')
    {
        if (*str == '\n')
        {
            uart_putc('\r');
        }

        uart_putc(*str);
        str++;
    }
}
