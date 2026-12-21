
#include <stdint.h>
#include "fsl_device_registers.h"

#include "gpio.h"
#include "uart.h"
#include "pwm.h"
#include "timer.h"
#include "spi.h"
#include "i2c.h"

static volatile uint32_t system_ms = 0U;

void SysTick_Handler(void)
{
    system_ms++;
}

static void delay_ms(uint32_t delay)
{
    uint32_t start = system_ms;

    while ((system_ms - start) < delay)
    {
    }
}

int main(void)
{
    /* GPIO initialization */
    led_init();

    /* UART initialization */
    if (uart_init(12000000U, 115200U) != 0)
    {
        while (1)
        {
        }
    }

    /* System tick: 1 ms */
    if (SysTick_Config(12000000U / 1000U) != 0U)
    {
        while (1)
        {
        }
    }

    uart_print("MCXA153 Bare Metal Project\r\n");
    uart_print("GPIO, UART, PWM, TIMER, SPI and I2C drivers included\r\n");

    while (1)
    {
        led_toggle();

        uart_print("Bare Metal Application Running\r\n");

        delay_ms(500U);
    }
}
