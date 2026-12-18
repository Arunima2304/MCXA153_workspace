#include <stdint.h>
#include "fsl_device_registers.h"
#include "gpio.h"
#include "uart.h"

static volatile uint32_t ms;

void SysTick_Handler(void)
{
    ms++;
}

static void delay_ms(uint32_t n)
{
    uint32_t start = ms;

    while (ms - start < n) {}
}

int main(void)
{
    led_init();
    uart_init();

    SysTick_Config(12000000u / 1000u);

    while (1)
    {
        led_toggle();
        uart_print("blink\r\n");
        delay_ms(500u);
    }
}