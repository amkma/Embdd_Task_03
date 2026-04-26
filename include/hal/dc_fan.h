#ifndef DC_FAN_H
#define DC_FAN_H

#include <stdint.h>

void dc_fan_init(void);
void dc_fan_set_speed_percent(uint8_t duty_percent);

#endif
