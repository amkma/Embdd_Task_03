#include "alarm_led.h"
#include "mcal_gpio.h"
#include "mcal_rcc.h"
#include "project_config.h"

void alarm_led_init(void)
{
    rcc_enable_gpio_port(ALARM_LED_PORT);
    gpio_configure_pin(ALARM_LED_PORT,
                       ALARM_LED_PIN,
                       GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL,
                       GPIO_SPEED_LOW,
                       GPIO_PULL_NONE,
                       0U);
    alarm_led_set(0U);
}

void alarm_led_set(uint8_t enabled)
{
    uint8_t level = (enabled != 0U) ? 1U : 0U;

#if ALARM_LED_ACTIVE_HIGH == 0
    level = (uint8_t)!level;
#endif

    gpio_write_pin(ALARM_LED_PORT, ALARM_LED_PIN, level);
}
