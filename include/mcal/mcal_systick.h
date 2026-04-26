#ifndef MCAL_SYSTICK_H
#define MCAL_SYSTICK_H

#include <stdint.h>

void systick_init(uint32_t core_clock_hz);
uint32_t systick_get_ms(void);
void delay_ms(uint32_t milliseconds);
void delay_us(uint32_t microseconds);

#endif
