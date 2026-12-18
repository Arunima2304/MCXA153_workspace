#include <stdint.h>
#include "fsl_device_registers.h"
#include "timer.h"

#define TIMER_INSTANCE CTIMER0
#define TIMER_MATCH    0U

static volatile uint32_t timer_ticks = 0U;

int timer_init(uint32_t timer_clock_hz, uint32_t interrupt_hz)
{
    uint32_t period;

    if (timer_clock_hz == 0U || interrupt_hz == 0U)
        return -1;

    if (interrupt_hz > timer_clock_hz)
        return -1;

    period = timer_clock_hz / interrupt_hz;

    if (period == 0U)
        return -1;

    TIMER_INSTANCE->TCR = CTIMER_TCR_CRST_MASK;
    TIMER_INSTANCE->TCR = 0U;

    TIMER_INSTANCE->PR = 0U;
    TIMER_INSTANCE->PC = 0U;
    TIMER_INSTANCE->TC = 0U;

    TIMER_INSTANCE->MR[TIMER_MATCH] = period;

    /* Interrupt and reset counter on Match 0 */
    TIMER_INSTANCE->MCR =
        CTIMER_MCR_MR0I_MASK |
        CTIMER_MCR_MR0R_MASK;

    /* Clear any pending Match 0 interrupt */
    TIMER_INSTANCE->IR = CTIMER_IR_MR0INT_MASK;

    timer_ticks = 0U;

    NVIC_ClearPendingIRQ(CTIMER0_IRQn);
    NVIC_EnableIRQ(CTIMER0_IRQn);

    return 0;
}

void timer_start(void)
{
    TIMER_INSTANCE->TCR = CTIMER_TCR_CEN_MASK;
}

void timer_stop(void)
{
    TIMER_INSTANCE->TCR = 0U;
}

uint32_t timer_get_ticks(void)
{
    return timer_ticks;
}

void timer_clear_ticks(void)
{
    timer_ticks = 0U;
}

void CTIMER0_IRQHandler(void)
{
    if ((TIMER_INSTANCE->IR & CTIMER_IR_MR0INT_MASK) != 0U)
    {
        TIMER_INSTANCE->IR = CTIMER_IR_MR0INT_MASK;
        timer_ticks++;
    }
}
