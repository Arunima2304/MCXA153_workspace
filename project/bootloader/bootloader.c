
#include <stdint.h>
#include "fsl_device_registers.h"

#define APP_START       0x00008000U
#define APP_FLASH_END   0x00020000U

#define APP_SRAM_START  0x20000000U
#define APP_SRAM_END    0x20006000U

static int application_is_valid(void)
{
    uint32_t app_sp =
        *(volatile uint32_t *)APP_START;

    uint32_t app_reset =
        *(volatile uint32_t *)(APP_START + 4U);

    if (app_sp < SRAM_START || app_sp > SRAM_END)
        return 0;

    if ((app_sp & 0x7U) != 0U)
        return 0;

    if ((app_reset & 1U) == 0U)
        return 0;

    if ((app_reset & ~1U) < APP_START ||
        (app_reset & ~1U) >= APP_FLASH_END)
        return 0;

    return 1;
}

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
        __disable_irq();

        SysTick->CTRL = 0U;
        SysTick->LOAD = 0U;
        SysTick->VAL = 0U;

        NVIC->ICER[0] = 0xFFFFFFFFU;
        NVIC->ICER[1] = 0xFFFFFFFFU;

        NVIC->ICPR[0] = 0xFFFFFFFFU;
        NVIC->ICPR[1] = 0xFFFFFFFFU;

        SCB->VTOR = APP_START;

        __DSB();
        __ISB();

        jump_to_application();
    }

    while (1) {}
}
