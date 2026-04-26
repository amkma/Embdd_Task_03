#ifndef ALARM_LED_H
#define ALARM_LED_H

#include <stdint.h>

void alarm_led_init(void);
void alarm_led_set(uint8_t enabled);

#endif
