#include <stdint.h>
#include "fsl_device_registers.h"
#include "pwm.h"

#define PWM_SUBMODULE 0U

static uint32_t pwm_period = 0U;
static uint8_t pwm_duty = 0U;

void pwm_init(uint32_t bus_clock_hz, uint32_t frequency_hz)
{
    if (bus_clock_hz == 0U || frequency_hz == 0U)
        return;

    pwm_period = bus_clock_hz / frequency_hz;

    if (pwm_period < 2U || pwm_period > 65535U)
    {
        pwm_period = 0U;
        return;
    }

    pwm_duty = 0U;

    FLEXPWM0->SM[PWM_SUBMODULE].INIT = 0U;
    FLEXPWM0->SM[PWM_SUBMODULE].VAL0 = 0U;
    FLEXPWM0->SM[PWM_SUBMODULE].VAL1 = (uint16_t)pwm_period;
    FLEXPWM0->SM[PWM_SUBMODULE].VAL2 = 0U;
    FLEXPWM0->SM[PWM_SUBMODULE].VAL3 = 0U;
}

void pwm_set_duty(uint8_t duty_percent)
{
    if (pwm_period == 0U)
        return;

    if (duty_percent > 100U)
        duty_percent = 100U;

    pwm_duty = duty_percent;

    uint32_t pulse_width = (pwm_period * pwm_duty) / 100U;

    FLEXPWM0->SM[PWM_SUBMODULE].VAL2 = 0U;
    FLEXPWM0->SM[PWM_SUBMODULE].VAL3 = (uint16_t)pulse_width;
}

void pwm_start(void)
{
    if (pwm_period != 0U)
        FLEXPWM0->MCTRL |= (1UL << PWM_SUBMODULE);
}

void pwm_stop(void)
{
    FLEXPWM0->MCTRL &= ~(1UL << PWM_SUBMODULE);
}

uint32_t pwm_get_period(void)
{
    return pwm_period;
}
