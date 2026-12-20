#include <stdint.h>
#include "fsl_device_registers.h"

#define APP_START       0x00008000U
#define APP_FLASH_END   0x00020000U

#define SRAM_START      0x20000000U
#define SRAM_END        0x20008000U

typedef void (*app_entry_t)(void);

/*
 * Branch to application.
 * r0 = application's initial stack pointer
 * r1 = application's reset handler
 */
__attribute__((naked, noreturn))
static void jump_to_application(uint32_t app_sp,
                                uint32_t app_reset)
{
    __asm volatile
    (
        "msr msp, r0 \n"
        "bx r1       \n"
    );
}

static int application_is_valid(void)
{
    uint32_t app_sp;
    uint32_t app_reset;

    app_sp = *(volatile uint32_t *)(APP_START);
    app_reset = *(volatile uint32_t *)(APP_START + 4U);

    /* Check stack pointer */
    if ((app_sp < SRAM_START) || (app_sp > SRAM_END))
        return 0;

    if ((app_sp & 0x7U) != 0U)
        return 0;

    /* Reset handler must have Thumb bit set */
    if ((app_reset & 1U) == 0U)
        return 0;

    /* Reset handler must be inside application Flash */
    if (((app_reset & ~1U) < APP_START) ||
        ((app_reset & ~1U) >= APP_FLASH_END))
        return 0;

    return 1;
}

static void start_application(void)
{
    uint32_t app_sp;
    uint32_t app_reset;

    app_sp = *(volatile uint32_t *)(APP_START);
    app_reset = *(volatile uint32_t *)(APP_START + 4U);

    /* Disable interrupts */
    __disable_irq();

    /* Stop SysTick */
    SysTick->CTRL = 0U;
    SysTick->LOAD = 0U;
    SysTick->VAL = 0U;

    /* Point vector table to application */
    SCB->VTOR = APP_START;

    __DSB();
    __ISB();

    /* Set application's stack and branch */
    jump_to_application(app_sp, app_reset);
}

int main(void)
{
    if (application_is_valid())
    {
        start_application();
    }

    /* No valid application: remain in recovery state */
    while (1)
    {
    }
}
