#ifndef MCAL_ADC_H
#define MCAL_ADC_H

#include <stdint.h>

typedef void (*adc_sample_callback_t)(uint16_t raw_sample);

void adc1_init_continuous_dma(uint8_t channel,
                              volatile uint16_t *sample_buffer,
                              adc_sample_callback_t callback);
void adc1_start(void);
void adc1_stop(void);

#endif
