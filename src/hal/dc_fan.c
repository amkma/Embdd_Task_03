#include "dc_fan.h"
#include "mcal_rcc.h"
#include "mcal_tim_pwm.h"
#include "project_config.h"

void dc_fan_init(void)
{
    tim3_pwm_ch1_init(rcc_get_tim3_clock_hz(), FAN_PWM_FREQUENCY_HZ);
    dc_fan_set_speed_percent(0U);
}

void dc_fan_set_speed_percent(uint8_t duty_percent)
{
    tim3_pwm_ch1_set_duty_percent(duty_percent);
}
