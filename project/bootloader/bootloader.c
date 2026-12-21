
#include <stdint.h>
#include "fsl_device_registers.h"

#define APP_START       0x00008000U
#define APP_FLASH_END   0x00020000U

/* Application SRAM region: 24 KB */
#define APP_SRAM_START  0x20000000U
#define APP_SRAM_END    0x20006000U

/*
 * Validate the application's initial stack pointer
 * and reset handler before jumping to the application.
 */
static int application_is_valid(void)
{
    uint32_t app_sp =
        *(volatile uint32_t *)APP_START;

    uint32_t app_reset =
        *(volatile uint32_t *)(APP_START + 4U);

    /* Check that initial stack pointer is within application SRAM */
    if ((app_sp < APP_SRAM_START) ||
        (app_sp > APP_SRAM_END))
    {
        return 0;
    }

    /* Cortex-M stack pointer must be 8-byte aligned */
    if ((app_sp & 0x7U) != 0U)
    {
        return 0;
    }

    /* Reset handler must have Thumb bit set */
    if ((app_reset & 1U) == 0U)
    {
        return 0;
    }

    /* Reset handler must point inside application flash */
    if (((app_reset & ~1U) < APP_START) ||
        ((app_reset & ~1U) >= APP_FLASH_END))
    {
        return 0;
    }

    return 1;
}

/*
 * Transfer execution to the application.
 * Load application's initial MSP and reset handler.
 */
__attribute__((naked, noreturn))
static void jump_to_application(void)
{
    __asm volatile
    (
        "ldr r0, =0x00008000 \n"
        "ldr r1, [r0]        \n"
        "ldr r2, [r0, #4]    \n"
        "msr msp, r1         \n"
        "bx r2               \n"
    );
}

int main(void)
{
    if (application_is_valid())
    {
        /* Disable interrupts */
        __disable_irq();

        /* Stop SysTick */
        SysTick->CTRL = 0U;
        SysTick->LOAD = 0U;
        SysTick->VAL  = 0U;

        /* Disable and clear pending NVIC interrupts */
        NVIC->ICER[0] = 0xFFFFFFFFU;
        NVIC->ICER[1] = 0xFFFFFFFFU;

        NVIC->ICPR[0] = 0xFFFFFFFFU;
        NVIC->ICPR[1] = 0xFFFFFFFFU;

        /* Set application's vector table */
        SCB->VTOR = APP_START;

        /* Ensure memory operations complete */
        __DSB();
        __ISB();

        /* Jump to application */
        jump_to_application();
    }

    /* Stay here if application is invalid */
    while (1)
    {
    }
}
