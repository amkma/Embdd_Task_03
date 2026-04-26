#ifndef LM35_H
#define LM35_H

#include <stdint.h>

typedef void (*lm35_sample_callback_t)(int16_t temperature_tenths_c);

void lm35_init(lm35_sample_callback_t callback);
void lm35_start(void);
int16_t lm35_raw_to_temperature_tenths(uint16_t raw_adc);

#endif
