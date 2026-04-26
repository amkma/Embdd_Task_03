#include "application.h"
#include <stdbool.h>
#include <stdint.h>
#include "alarm_led.h"
#include "cooling_state_machine.h"
#include "dc_fan.h"
#include "lcd1602.h"
#include "lm35.h"
#include "core_cm4_min.h"
#include "mcal_systick.h"
#include "project_config.h"

static volatile int16_t g_latest_temperature_tenths_c;
static volatile bool g_temperature_ready;
static CoolingStateMachine g_cooling_machine;

static void temperature_sample_callback(int16_t temperature_tenths_c)
{
    g_latest_temperature_tenths_c = temperature_tenths_c;
    g_temperature_ready = true;
}

static bool take_temperature_sample(int16_t *temperature_tenths_c)
{
    bool has_sample = false;

    __disable_irq();
    if (g_temperature_ready)
    {
        *temperature_tenths_c = g_latest_temperature_tenths_c;
        g_temperature_ready = false;
        has_sample = true;
    }
    __enable_irq();

    return has_sample;
}

static void apply_cooling_output(const CoolingOutput *output,
                                 int16_t temperature_tenths_c)
{
    dc_fan_set_speed_percent(output->fan_duty_percent);
    alarm_led_set(output->alarm_enabled ? 1U : 0U);

    lcd1602_show_temperature(temperature_tenths_c);

    if (output->show_overheat_warning)
    {
        lcd1602_show_overheat(output->fan_duty_percent);
    }
    else
    {
        lcd1602_show_fan(output->fan_duty_percent);
    }
}

void application_init(void)
{
    systick_init(SYSTEM_CORE_CLOCK_HZ);
    cooling_sm_init(&g_cooling_machine);

    alarm_led_init();
    dc_fan_init();
    lcd1602_init();

    lcd1602_show_temperature(0);
    lcd1602_show_fan(0U);

    lm35_init(temperature_sample_callback);
    lm35_start();
}

void application_run(void)
{
    for (;;)
    {
        int16_t temperature_tenths_c;

        if (take_temperature_sample(&temperature_tenths_c))
        {
            const CoolingOutput output =
                cooling_sm_handle_temperature(&g_cooling_machine, temperature_tenths_c);
            apply_cooling_output(&output, temperature_tenths_c);
        }

        __WFI();
    }
}
