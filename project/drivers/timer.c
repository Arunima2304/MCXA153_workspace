#include <stdint.h>
#include "fsl_device_registers.h"
#include "timer.h"

#define TIMER_INSTANCE       CTIMER0
#define TIMER_MATCH          0U

#define TIMER_SOURCE_CLOCK   12000000U

static volatile uint32_t timer_ticks = 0U;


/*
 * Initialize CTIMER0.
 *
 * Clock source: FRO 12 MHz
 * Prescaler: 0
 * Match channel: Match 0
 * Interrupt: Enabled
 * Counter reset: On Match 0
 *
 * timer_clock_hz must be 12000000 Hz.
 */
int timer_init(uint32_t timer_clock_hz, uint32_t interrupt_hz)
{
    uint32_t period;

    /*
     * Step 1: Validate input parameters.
     */
    if ((timer_clock_hz != TIMER_SOURCE_CLOCK) ||
        (interrupt_hz == 0U))
    {
        return -1;
    }

    if (interrupt_hz > timer_clock_hz)
    {
        return -1;
    }

    period = timer_clock_hz / interrupt_hz;

    if (period == 0U)
    {
        return -1;
    }

    /*
     * Step 2: Enable FRO 12 MHz peripheral output.
     */
    SCG0->SIRCCSR &= ~SCG_SIRCCSR_LK_MASK;

    SCG0->SIRCCSR |=
        SCG_SIRCCSR_SIRC_CLK_PERIPH_EN_MASK;

    SCG0->SIRCCSR |= SCG_SIRCCSR_LK_MASK;

    /*
     * Step 3: Select FRO 12 MHz as CTIMER0 clock.
     */
    MRCC0->MRCC_CTIMER0_CLKSEL = 0U;
    MRCC0->MRCC_CTIMER0_CLKDIV = 0U;

    /*
     * Step 4: Release CTIMER0 from reset.
     */
    MRCC0->MRCC_GLB_RST0_SET =
        MRCC_MRCC_GLB_RST0_CTIMER0_MASK;

    /*
     * Step 5: Enable CTIMER0 peripheral clock.
     */
    MRCC0->MRCC_GLB_CC0_SET =
        MRCC_MRCC_GLB_CC0_CTIMER0_MASK;

    /*
     * Step 6: Reset and stop timer.
     */
    TIMER_INSTANCE->TCR = CTIMER_TCR_CRST_MASK;
    TIMER_INSTANCE->TCR = 0U;

    /*
     * Step 7: Configure prescaler and counter.
     */
    TIMER_INSTANCE->PR = 0U;
    TIMER_INSTANCE->PC = 0U;
    TIMER_INSTANCE->TC = 0U;

    /*
     * Step 8: Configure Match 0.
     *
     * Counter starts at zero.
     * Therefore match value = period - 1.
     */
    TIMER_INSTANCE->MR[TIMER_MATCH] = period - 1U;

    /*
     * Step 9: Enable interrupt and reset
     * counter on Match 0.
     */
    TIMER_INSTANCE->MCR =
        CTIMER_MCR_MR0I_MASK |
        CTIMER_MCR_MR0R_MASK;

    /*
     * Step 10: Clear pending interrupt flags.
     */
    TIMER_INSTANCE->IR = CTIMER_IR_MR0INT_MASK;

    timer_ticks = 0U;

    /*
     * Step 11: Configure NVIC.
     */
    NVIC_DisableIRQ(CTIMER0_IRQn);

    NVIC_ClearPendingIRQ(CTIMER0_IRQn);

    NVIC_EnableIRQ(CTIMER0_IRQn);

    return 0;
}


/*
 * Start CTIMER0.
 */
void timer_start(void)
{
    /* Clear any previous Match 0 interrupt. */
    TIMER_INSTANCE->IR = CTIMER_IR_MR0INT_MASK;

    /* Enable timer counter. */
    TIMER_INSTANCE->TCR = CTIMER_TCR_CEN_MASK;
}


/*
 * Stop CTIMER0.
 */
void timer_stop(void)
{
    TIMER_INSTANCE->TCR = 0U;
}


/*
 * Return number of timer interrupts.
 */
uint32_t timer_get_ticks(void)
{
    return timer_ticks;
}


/*
 * Reset software tick counter.
 */
void timer_clear_ticks(void)
{
    timer_ticks = 0U;
}


/*
 * CTIMER0 interrupt handler.
 */
void CTIMER0_IRQHandler(void)
{
    /*
     * Check Match 0 interrupt flag.
     */
    if ((TIMER_INSTANCE->IR &
         CTIMER_IR_MR0INT_MASK) != 0U)
    {
        /*
         * Clear interrupt flag.
         */
        TIMER_INSTANCE->IR = CTIMER_IR_MR0INT_MASK;

        /*
         * Increment software tick counter.
         */
        timer_ticks++;
    }
}
