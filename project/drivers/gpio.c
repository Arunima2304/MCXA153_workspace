#include <stdint.h>
#include "fsl_device_registers.h"
#include "gpio.h"

#define LED 12u
#define LED_MASK (1u << LED)

void led_init(void)
{
    uint32_t bits =
        MRCC_MRCC_GLB_CC1_PORT3_MASK |
        MRCC_MRCC_GLB_CC1_GPIO3_MASK;

    MRCC0->MRCC_GLB_RST1_SET = bits;
    MRCC0->MRCC_GLB_CC1_SET = bits;

    PORT3->PCR[LED] = 0u;

    GPIO3->PSOR = LED_MASK;
    GPIO3->PDDR |= LED_MASK;
}

void led_toggle(void)
{
    GPIO3->PTOR = LED_MASK;
}