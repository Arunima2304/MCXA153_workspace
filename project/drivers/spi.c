#include <stdint.h>
#include "fsl_device_registers.h"
#include "spi.h"

#define SPI_INSTANCE       LPSPI0
#define SPI_TIMEOUT        1000000U

#define SPI_TCR_FRAMESZ_MASK  (0xFFFU)
#define SPI_TCR_FRAMESZ_8BIT  (7U)

#define SPI_SR_TDF_MASK       (1U << 0)
#define SPI_SR_RDF_MASK       (1U << 1)
#define SPI_SR_MBF_MASK       (1U << 24)

#define SPI_TCR_CPHA_MASK     (1U << 30)
#define SPI_TCR_CPOL_MASK     (1U << 31)

static uint8_t spi_initialized = 0U;

static int spi_wait_flag(uint32_t mask)
{
    uint32_t timeout = SPI_TIMEOUT;

    while (((SPI_INSTANCE->SR & mask) == 0U) && (timeout > 0U))
    {
        timeout--;
    }

    return (timeout > 0U) ? 0 : -1;
}

void spi_init(void)
{
    /* Disable LPSPI before configuration */
    SPI_INSTANCE->CR = 0U;

    /* Clear status flags */
    SPI_INSTANCE->SR = 0x3F00U;

    /* Configure master mode */
    SPI_INSTANCE->CFGR1 = (1U << 0);

    /* Configure 8-bit transfer */
    SPI_INSTANCE->TCR =
        SPI_TCR_FRAMESZ_8BIT;

    /* Configure FIFO watermarks */
    SPI_INSTANCE->FCR = 0U;

    /* Enable peripheral */
    SPI_INSTANCE->CR = (1U << 0);

    spi_initialized = 1U;
}

uint8_t spi_transfer(uint8_t data)
{
    uint32_t timeout = SPI_TIMEOUT;

    if (spi_initialized == 0U)
    {
        return 0U;
    }

    if (spi_wait_flag(SPI_SR_TDF_MASK) != 0)
    {
        return 0U;
    }

    SPI_INSTANCE->TDR = data;

    timeout = SPI_TIMEOUT;

    while (((SPI_INSTANCE->SR & SPI_SR_RDF_MASK) == 0U) &&
           (timeout > 0U))
    {
        timeout--;
    }

    if (timeout == 0U)
    {
        return 0U;
    }

    return (uint8_t)(SPI_INSTANCE->RDR & 0xFFU);
}

void spi_write(const uint8_t *data, uint32_t length)
{
    if ((data == 0) || (spi_initialized == 0U))
    {
        return;
    }

    for (uint32_t i = 0U; i < length; i++)
    {
        (void)spi_transfer(data[i]);
    }
}

void spi_read(uint8_t *data, uint32_t length)
{
    if ((data == 0) || (spi_initialized == 0U))
    {
        return;
    }

    for (uint32_t i = 0U; i < length; i++)
    {
        data[i] = spi_transfer(0xFFU);
    }
}
