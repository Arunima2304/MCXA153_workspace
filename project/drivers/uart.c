#include <stdint.h>
#include "fsl_device_registers.h"
#include "uart.h"

/*
 * LPUART0 register-level driver.
 *
 * Configuration:
 * - Clock source: FRO 12 MHz
 * - LPUART0 functional clock: 12 MHz
 * - TX pin: P0_3, ALT2 (verify against device pin mux)
 * - Transmitter enabled after initialization.
 */

#define UART_INSTANCE       LPUART0

#define UART_SOURCE_CLOCK   12000000U

#define UART_MIN_OSR        4U
#define UART_MAX_OSR        32U
#define UART_DEFAULT_OSR    16U
#define UART_MAX_SBR        0x1FFFU


/*
 * Calculate the best OSR and SBR combination.
 *
 * Baud rate = source_clock / (OSR * SBR)
 *
 * Selects the combination with minimum baud error.
 * For equal errors, prefer OSR closest to 16.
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

        calculated_sbr =
            ((uint64_t)source_clock_hz + denominator / 2U)
            / denominator;

        if ((calculated_sbr == 0U) ||
            (calculated_sbr > UART_MAX_SBR))
        {
            continue;
        }

        sbr = (uint32_t)calculated_sbr;

        actual_baud_64 =
            ((uint64_t)source_clock_hz +
             ((uint64_t)osr * sbr) / 2U) /
            ((uint64_t)osr * sbr);

        actual_baud = (uint32_t)actual_baud_64;

        error = (actual_baud > baud_rate)
              ? (actual_baud - baud_rate)
              : (baud_rate - actual_baud);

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
 * Initialize LPUART0.
 */
int uart_init(uint32_t source_clock_hz, uint32_t baud_rate)
{
    uint32_t osr;
    uint32_t sbr;
    uint32_t baud_config;

    /*
     * Step 1: Validate parameters before touching hardware.
     */
    if ((source_clock_hz != UART_SOURCE_CLOCK) ||
        (baud_rate == 0U))
    {
        return -1;
    }

    /*
     * Step 2: Calculate baud configuration.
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
     * Step 3: Enable FRO 12 MHz peripheral output.
     */
    SCG0->SIRCCSR &= ~SCG_SIRCCSR_LK_MASK;

    SCG0->SIRCCSR |=
        SCG_SIRCCSR_SIRC_CLK_PERIPH_EN_MASK;

    SCG0->SIRCCSR |= SCG_SIRCCSR_LK_MASK;

    /*
     * Step 4: Select FRO 12 MHz as LPUART0 clock.
     */
    MRCC0->MRCC_LPUART0_CLKSEL = 0U;
    MRCC0->MRCC_LPUART0_CLKDIV = 0U;

    /*
     * Step 5: Release LPUART0 and PORT0 from reset.
     */
    MRCC0->MRCC_GLB_RST0_SET =
        MRCC_MRCC_GLB_RST0_LPUART0_MASK |
        MRCC_MRCC_GLB_RST0_PORT0_MASK;

    /*
     * Step 6: Enable peripheral clocks.
     */
    MRCC0->MRCC_GLB_CC0_SET =
        MRCC_MRCC_GLB_CC0_LPUART0_MASK |
        MRCC_MRCC_GLB_CC0_PORT0_MASK;

    /*
     * Step 7: Configure P0_3 as LPUART0_TXD.
     *
     * Verify ALT2 against the MCXA153 pin mux table.
     */
    PORT0->PCR[3] = PORT_PCR_MUX(2U);

    /*
     * Step 8: Disable transmitter and receiver.
     */
    UART_INSTANCE->CTRL &=
        ~(LPUART_CTRL_TE_MASK |
          LPUART_CTRL_RE_MASK);

    /*
     * Step 9: Configure baud rate.
     *
     * OSR register field stores OSR - 1.
     */
    baud_config =
        LPUART_BAUD_OSR(osr - 1U) |
        LPUART_BAUD_SBR(sbr);

    /*
     * For OSR below 8, enable BOTHEDGE.
     */
    if (osr < 8U)
    {
        baud_config |= LPUART_BAUD_BOTHEDGE_MASK;
    }

    UART_INSTANCE->BAUD = baud_config;

    /*
     * Step 10: Enable transmitter.
     */
    UART_INSTANCE->CTRL |= LPUART_CTRL_TE_MASK;

    return 0;
}


/*
 * Transmit one character.
 */
void uart_putc(char c)
{
    while ((UART_INSTANCE->STAT &
            LPUART_STAT_TDRE_MASK) == 0U)
    {
    }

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
        if (*str == '\n')
        {
            uart_putc('\r');
        }

        uart_putc(*str);
        str++;
    }
}
