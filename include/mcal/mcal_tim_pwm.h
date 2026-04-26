#ifndef MCAL_TIM_PWM_H
#define MCAL_TIM_PWM_H

#include <stdint.h>
#include "stm32f401xx.h"

void tim3_pwm_ch1_init(uint32_t timer_clock_hz, uint32_t pwm_frequency_hz);
void tim3_pwm_ch1_set_duty_percent(uint8_t duty_percent);

#endif
