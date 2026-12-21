#include <stdint.h>
#include "fsl_device_registers.h"

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;

int main(void);

void Default_Handler(void)
{
    while (1) {}
}

void SysTick_Handler(void)
    __attribute__((weak, alias("Default_Handler")));

void CTIMER0_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));


void Reset_Handler(void)
{
    /* Application vector table is located at 0x8000 */
    SCB->VTOR = 0x00008000U;

    __DSB();
    __ISB();

    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
        *dst++ = *src++;

    for (dst = &_sbss; dst < &_ebss;)
        *dst++ = 0U;

    main();

    while (1) {}
}


#define D Default_Handler
#define D8 D, D, D, D, D, D, D, D
#define D7 D, D, D, D, D, D, D

__attribute__((section(".isr_vector"), used))
void (* const vectors[])(void) =
{
    /* Core exception vectors: entries 0-15 */
    (void (*)(void))(&_estack),
    Reset_Handler,
    D, D, D, D, D,
    0, 0, 0, 0,
    D, D, 0,
    D,
    SysTick_Handler,

    /* External IRQ entries 0-38 */
    D8, D8, D8, D8, D7,

    /* External IRQ 39: CTIMER0 */
    CTIMER0_IRQHandler
};
