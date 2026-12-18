#ifndef PWM_H
#define PWM_H

#include <stdint.h>

void pwm_init(uint32_t bus_clock_hz, uint32_t frequency_hz);
void pwm_set_duty(uint8_t duty_percent);
void pwm_start(void);
void pwm_stop(void);
uint32_t pwm_get_period(void);

#endif
