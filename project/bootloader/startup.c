
#include <stdint.h>
#include "fsl_device_registers.h"

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

int main(void);

void Default_Handler(void)
{
    while (1) {}
}

void Reset_Handler(void)
{
    /* Bootloader vector table starts at Flash address 0 */
    SCB->VTOR = 0x00000000U;

    __DSB();
    __ISB();

    /* Copy initialised data from Flash to RAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
        *dst++ = *src++;

    /* Clear BSS */
    for (dst = &_sbss; dst < &_ebss;)
        *dst++ = 0U;

/* The bootloader disables interrupts before jumping here */
__enable_irq();

/* Start application */
main();

    while (1) {}
}

void CTIMER0_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));

#define D  Default_Handler
#define D8 D, D, D, D, D, D, D, D
#define D7 D, D, D, D, D, D, D

/* 16 core vectors + 40 external interrupt vectors */
__attribute__((section(".isr_vector"), used))
void (* const vectors[])(void) =
{
    (void (*)(void))(&_estack),
    Reset_Handler,

    /* Core exception vectors */
    D, D, D, D, D,
    0, 0, 0, 0,
    D, D, 0, D, D,

    /* External IRQ 0 to IRQ 38 */
    D8, D8, D8, D8, D7,

    /* External IRQ 39 */
    CTIMER0_IRQHandler
};
