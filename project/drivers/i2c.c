#include <stdint.h>
#include "fsl_device_registers.h"
#include "i2c.h"

#define I2C_INSTANCE LPI2C0
#define I2C_TIMEOUT  1000000U

#define I2C_MSR_TDF_MASK  (1U << 0)
#define I2C_MSR_RDF_MASK  (1U << 1)
#define I2C_MSR_NDF_MASK  (1U << 10)
#define I2C_MSR_ALF_MASK  (1U << 11)
#define I2C_MSR_MBF_MASK  (1U << 24)
#define I2C_MSR_MBF_MASK  (1U << 24)

#define I2C_MCR_MEN_MASK  (1U << 0)

#define I2C_MTDR_CMD_START  (4U << 8)
#define I2C_MTDR_CMD_STOP   (2U << 8)
#define I2C_MTDR_CMD_TX     (0U << 8)
#define I2C_MTDR_CMD_RX     (1U << 8)

static uint8_t i2c_initialized;

static int wait_status(uint32_t mask)
{
    uint32_t timeout = I2C_TIMEOUT;

    while (((I2C_INSTANCE->MSR & mask) == 0U) && timeout--)
    {
    }

    return (timeout == 0U) ? -1 : 0;
}

static int check_error(void)
{
    uint32_t status = I2C_INSTANCE->MSR;

    if ((status & (I2C_MSR_NDF_MASK | I2C_MSR_ALF_MASK)) != 0U)
    {
        I2C_INSTANCE->MSR =
            I2C_MSR_NDF_MASK | I2C_MSR_ALF_MASK;
        return -1;
    }

    return 0;
}

void i2c_init(void)
{
    I2C_INSTANCE->MCR = 0U;

    I2C_INSTANCE->MCR = I2C_MCR_MEN_MASK;

    I2C_INSTANCE->MIER = 0U;

    I2C_INSTANCE->MSR =
        0x7F00U | I2C_MSR_NDF_MASK | I2C_MSR_ALF_MASK;

    i2c_initialized = 1U;
}

int i2c_start(uint8_t address, uint8_t read)
{
    uint32_t command;

    if (i2c_initialized == 0U || address > 0x7FU)
        return -1;

    command = I2C_MTDR_CMD_START |
              ((uint32_t)address << 1U) |
              (read ? 1U : 0U);

    if (wait_status(I2C_MSR_TDF_MASK) != 0)
        return -1;

    I2C_INSTANCE->MTDR = command;

    if (wait_status(I2C_MSR_TDF_MASK) != 0)
        return -1;

    return check_error();
}

int i2c_write(uint8_t data)
{
    if (i2c_initialized == 0U)
        return -1;

    if (wait_status(I2C_MSR_TDF_MASK) != 0)
        return -1;

    I2C_INSTANCE->MTDR = I2C_MTDR_CMD_TX | data;

    if (wait_status(I2C_MSR_TDF_MASK) != 0)
        return -1;

    return check_error();
}

int i2c_read(uint8_t *data, uint8_t acknowledge)
{
    if (i2c_initialized == 0U || data == 0)
        return -1;

    if (wait_status(I2C_MSR_TDF_MASK) != 0)
        return -1;

    I2C_INSTANCE->MTDR =
        I2C_MTDR_CMD_RX | 0U;

    if (wait_status(I2C_MSR_RDF_MASK) != 0)
        return -1;

    *data = (uint8_t)(I2C_INSTANCE->MRDR & 0xFFU);

    (void)acknowledge;
    return check_error();
}

void i2c_stop(void)
{
    if (i2c_initialized == 0U)
        return;

    if (wait_status(I2C_MSR_TDF_MASK) == 0)
    {
        I2C_INSTANCE->MTDR = I2C_MTDR_CMD_STOP;
    }
}
