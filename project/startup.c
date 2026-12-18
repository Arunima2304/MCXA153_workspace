#include <stdint.h>

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
int main(void);

void Default_Handler(void) { while (1) {} }
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

void Reset_Handler(void)
{
    uint32_t *src = &_sidata, *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;          /* copy .data */
    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;  /* clear .bss */
    main();
    while (1) {}
}

__attribute__((section(".isr_vector"), used))
void (* const vectors[])(void) = {
    (void (*)(void))&_estack,        /* initial stack pointer */
    Reset_Handler,
    Default_Handler,                 /* NMI */
    Default_Handler,                 /* HardFault */
    Default_Handler, Default_Handler, Default_Handler, Default_Handler,
    0, 0, 0,
    Default_Handler,                 /* SVC */
    Default_Handler, 0,
    Default_Handler,                 /* PendSV */
    SysTick_Handler
};