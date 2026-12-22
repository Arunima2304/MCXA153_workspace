#include <stdint.h>
#include "fsl_device_registers.h"

#include "gpio.h"
#include "uart.h"
#include "pwm.h"
#include "timer.h"
#include "spi.h"
#include "i2c.h"

/*
 * System millisecond counter.
 * Updated by SysTick interrupt.
 */
static volatile uint32_t system_ms = 0U;


/*
 * SysTick interrupt handler.
 */
void SysTick_Handler(void)
{
    system_ms++;
}


/*
 * Blocking delay using SysTick.
 */
static void delay_ms(uint32_t delay)
{
    uint32_t start = system_ms;

    while ((system_ms - start) < delay)
    {
    }
}


int main(void)
{
    uint32_t last_timer_report = 0U;
    uint32_t current_timer_ticks;

    /*
     * Step 1: Initialize GPIO.
     */
    led_init();

    /*
     * Step 2: Initialize UART.
     * Clock = 12 MHz
     * Baud rate = 115200
     */
    if (uart_init(12000000U, 115200U) != 0)
    {
        while (1)
        {
        }
    }

    /*
     * Step 3: Configure SysTick.
     * Interrupt frequency = 1000 Hz (1 ms).
     */
    if (SysTick_Config(12000000U / 1000U) != 0U)
    {
        while (1)
        {
        }
    }

    /*
     * Step 4: Initialize CTIMER0.
     * Clock = 12 MHz
     * Interrupt frequency = 1000 Hz.
     */
    if (timer_init(12000000U, 1000U) != 0)
    {
        uart_print("CTIMER0 initialization failed\r\n");

        while (1)
        {
        }
    }

    /*
     * Step 5: Start CTIMER0.
     */
    timer_start();

    /*
     * Step 6: Print startup messages.
     */
    uart_print("\r\n");
    uart_print("MCXA153 Bare Metal Project\r\n");
    uart_print("GPIO initialized\r\n");
    uart_print("UART initialized\r\n");
    uart_print("SysTick initialized\r\n");
    uart_print("CTIMER0 initialized\r\n");
    uart_print("GPIO, UART, PWM, TIMER, SPI and I2C drivers included\r\n");

    /*
     * Step 7: Main application loop.
     */
    while (1)
    {
        /*
         * GPIO test: Toggle LED.
         */
        led_toggle();

        uart_print("Bare Metal Application Running\r\n");

        /*
         * CTIMER0 test:
         * Approximately 1000 interrupts = 1 second.
         */
        current_timer_ticks = timer_get_ticks();

        if ((current_timer_ticks - last_timer_report) >= 1000U)
        {
            last_timer_report = current_timer_ticks;

            uart_print("CTIMER0: 1 second elapsed\r\n");
        }

        /*
         * SysTick-based delay.
         */
        delay_ms(500U);
    }
}
