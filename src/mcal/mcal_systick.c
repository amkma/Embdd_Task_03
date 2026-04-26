#include "mcal_systick.h"
#include "core_cm4_min.h"

static volatile uint32_t g_ms_ticks;
static uint32_t g_cycles_per_microsecond = 16U;

void systick_init(uint32_t core_clock_hz)
{
    g_cycles_per_microsecond = core_clock_hz / 1000000UL;

    CoreDebug_DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0U;
    DWT->CTRL |= 1UL;

    SysTick->LOAD = (core_clock_hz / 1000UL) - 1UL;
    SysTick->VAL = 0U;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk
                  | SysTick_CTRL_TICKINT_Msk
                  | SysTick_CTRL_ENABLE_Msk;
}

uint32_t systick_get_ms(void)
{
    return g_ms_ticks;
}

void delay_ms(uint32_t milliseconds)
{
    const uint32_t start = g_ms_ticks;
    while ((uint32_t)(g_ms_ticks - start) < milliseconds)
    {
    }
}

void delay_us(uint32_t microseconds)
{
    const uint32_t start = DWT->CYCCNT;
    const uint32_t cycles = microseconds * g_cycles_per_microsecond;
    while ((uint32_t)(DWT->CYCCNT - start) < cycles)
    {
    }
}

void SysTick_Handler(void)
{
    g_ms_ticks++;
}
