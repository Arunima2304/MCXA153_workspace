#include <stdint.h>
#include "fsl_device_registers.h"
#include "gpio.h"
#include "uart.h"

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
    led_init();

    /*
     * UART source clock assumption: 12 MHz.
     * Baud rate: 115200 bits per second.
     */
    if (uart_init(12000000U, 115200U) != 0)
    {
        while (1)
        {
        }
    }

    if (SysTick_Config(12000000U / 1000U) != 0U)
    {
        while (1)
        {
        }
    }

    uart_print("MCXA153 Bare Metal Project\r\n");

    while (1)
    {
        led_toggle();
        uart_print("GPIO and UART application running\r\n");
        delay_ms(500U);
    }
}
