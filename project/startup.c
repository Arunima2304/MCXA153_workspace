
#include <stdint.h>
#include "fsl_device_registers.h"

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;

int main(void);

/* Vector table declaration */
extern void (* const vectors[])(void);

/* Default handler for unimplemented interrupts */
void Default_Handler(void)
{
    while (1)
    {
    }
}

/* Weak interrupt handlers */

void SysTick_Handler(void)
    __attribute__((weak, alias("Default_Handler")));

void CTIMER0_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));


/* Reset handler */

void Reset_Handler(void)
{
    /*
     * Configure Vector Table Offset Register.
     * Current application vector table starts at FLASH address 0x00000000.
     */
    SCB->VTOR = (uint32_t)(uintptr_t)vectors;

    __DSB();
    __ISB();

    /* Copy initialized data from FLASH to RAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst++ = *src++;
    }

    /* Initialize BSS section to zero */
    for (dst = &_sbss; dst < &_ebss;)
    {
        *dst++ = 0U;
    }

    /* Start application */
    main();

    while (1)
    {
    }
}


/* Default interrupt entries */

#define D   Default_Handler
#define D8  D, D, D, D, D, D, D, D
#define D7  D, D, D, D, D, D, D


/*
 * MCXA153 Cortex-M33 interrupt vector table
 *
 * Core exceptions:  16 entries
 * External IRQs:    80 entries (IRQ 0-79)
 *
 * Total:            96 entries
 * Size:             384 bytes
 */

__attribute__((section(".isr_vector"),
               used,
               aligned(512)))

void (* const vectors[])(void) =
{
    /* Core exception vectors: 0-15 */

    (void (*)(void))(&_estack),  /* 0: Initial Stack Pointer */
    Reset_Handler,               /* 1: Reset */

    D,                            /* 2: NMI */
    D,                            /* 3: HardFault */
    D,                            /* 4: MemManage */
    D,                            /* 5: BusFault */
    D,                            /* 6: UsageFault */
    D,                            /* 7: SecureFault */

    0,                            /* 8: Reserved */
    0,                            /* 9: Reserved */
    0,                            /* 10: Reserved */

    D,                            /* 11: SVCall */
    D,                            /* 12: Debug Monitor */
    0,                            /* 13: Reserved */
    D,                            /* 14: PendSV */
    SysTick_Handler,              /* 15: SysTick */


    /* External IRQ vectors: 0-31 */

    D8,                           /* IRQ 0-7 */
    D8,                           /* IRQ 8-15 */
    D8,                           /* IRQ 16-23 */
    D8,                           /* IRQ 24-31 */


    /* External IRQ vectors: 32-39 */

    D7,                           /* IRQ 32-38 */
    CTIMER0_IRQHandler,            /* IRQ 39 */


    /* External IRQ vectors: 40-79 */

    D8,                           /* IRQ 40-47 */
    D8,                           /* IRQ 48-55 */
    D8,                           /* IRQ 56-63 */
    D8,                           /* IRQ 64-71 */
    D8                            /* IRQ 72-79 */
};

#undef D
#undef D8
#undef D7
