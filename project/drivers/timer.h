#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

int timer_init(uint32_t timer_clock_hz, uint32_t interrupt_hz);
void timer_start(void);
void timer_stop(void);
uint32_t timer_get_ticks(void);
void timer_clear_ticks(void);

#endif
