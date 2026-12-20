
#include <stdint.h>
#include "fsl_device_registers.h"
#include "uart.h"

/*
 * LPUART0 register-level driver.
 *
 * Assumptions:
 * - LPUART0 peripheral clock is already enabled.
 * - TX pin is already configured for LPUART0.
 * - source_clock_hz is the actual LPUART0 functional clock.
 */

#define UART_INSTANCE       LPUART0

#define UART_MIN_OSR        4U
#define UART_MAX_OSR        32U
#define UART_DEFAULT_OSR    16U
#define UART_MAX_SBR        0x1FFFU


/*
 * Calculate the best OSR and SBR combination.
 *
 * Baud rate = source_clock / (OSR * SBR)
 *
 * Tests all supported OSR values and selects
 * the combination with the smallest baud error.
 *
 * If errors are equal, prefer OSR closest to 16.
 */
static int uart_calculate_baud(
    uint32_t source_clock_hz,
    uint32_t baud_rate,
    uint32_t *best_osr,
    uint32_t *best_sbr)
{
    uint32_t osr;
    uint32_t best_error = UINT32_MAX;
    uint32_t best_distance = UINT32_MAX;

    if ((source_clock_hz == 0U) ||
        (baud_rate == 0U) ||
        (best_osr == 0) ||
        (best_sbr == 0))
    {
        return -1;
    }

    for (osr = UART_MIN_OSR; osr <= UART_MAX_OSR; osr++)
    {
        uint64_t denominator;
        uint64_t calculated_sbr;
        uint64_t actual_baud_64;

        uint32_t sbr;
        uint32_t actual_baud;
        uint32_t error;
        uint32_t distance;

        denominator = (uint64_t)osr * baud_rate;

        /* Round SBR to nearest integer */
        calculated_sbr =
            ((uint64_t)source_clock_hz + denominator / 2U)
            / denominator;

        /* Validate SBR range */
        if ((calculated_sbr == 0U) ||
            (calculated_sbr > UART_MAX_SBR))
        {
            continue;
        }

        sbr = (uint32_t)calculated_sbr;

        /* Calculate actual baud rate */
        actual_baud_64 =
            ((uint64_t)source_clock_hz +
             ((uint64_t)osr * sbr) / 2U) /
            ((uint64_t)osr * sbr);

        actual_baud = (uint32_t)actual_baud_64;

        /* Calculate absolute baud error */
        error = (actual_baud > baud_rate)
              ? (actual_baud - baud_rate)
              : (baud_rate - actual_baud);

        /* Prefer OSR closest to 16 for equal errors */
        distance = (osr > UART_DEFAULT_OSR)
                 ? (osr - UART_DEFAULT_OSR)
                 : (UART_DEFAULT_OSR - osr);

        if ((error < best_error) ||
            ((error == best_error) &&
             (distance < best_distance)))
        {
            best_error = error;
            best_distance = distance;

            *best_osr = osr;
            *best_sbr = sbr;
        }
    }

    if (best_error == UINT32_MAX)
    {
        return -1;
    }

    return 0;
}


/*
 * Initialize LPUART0 transmitter.
 */
int uart_init(uint32_t source_clock_hz, uint32_t baud_rate)
{
    uint32_t osr;
    uint32_t sbr;
    uint32_t baud_config;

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
     * Calculate optimal OSR and SBR.
     */
    if (uart_calculate_baud(
            source_clock_hz,
            baud_rate,
            &osr,
            &sbr) != 0)
    {
        return -1;
    }

    /*
     * Configure baud rate.
     *
     * OSR field stores OSR - 1.
     */
    baud_config =
        LPUART_BAUD_OSR(osr - 1U) |
        LPUART_BAUD_SBR(sbr);

    /*
     * For OSR below 8, enable BOTHEDGE sampling.
     */
    if (osr < 8U)
    {
        baud_config |= LPUART_BAUD_BOTHEDGE_MASK;
    }

    UART_INSTANCE->BAUD = baud_config;

    /*
     * Enable transmitter.
     */
    UART_INSTANCE->CTRL |= LPUART_CTRL_TE_MASK;

    return 0;
}


/*
 * Transmit one character.
 */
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


/*
 * Transmit a string.
 */
void uart_print(const char *str)
{
    if (str == 0)
    {
        return;
    }

    while (*str != '\0')
    {
        /*
         * Convert newline to CR + LF.
         */
        if (*str == '\n')
        {
            uart_putc('\r');
        }

        uart_putc(*str);
        str++;
    }
}
