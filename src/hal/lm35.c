#include "lm35.h"
#include "mcal_adc.h"
#include "project_config.h"

static lm35_sample_callback_t g_lm35_callback;

static void lm35_adc_callback(uint16_t raw_sample)
{
    if (g_lm35_callback != 0)
    {
        g_lm35_callback(lm35_raw_to_temperature_tenths(raw_sample));
    }
}

void lm35_init(lm35_sample_callback_t callback)
{
    static volatile uint16_t s_adc_sample;

    g_lm35_callback = callback;
    adc1_init_continuous_dma(LM35_ADC_CHANNEL, &s_adc_sample, lm35_adc_callback);
}

void lm35_start(void)
{
    adc1_start();
}

int16_t lm35_raw_to_temperature_tenths(uint16_t raw_adc)
{
    const uint32_t rounded_mv = (((uint32_t)raw_adc * LM35_VREF_MV) + 2047UL) / 4095UL;
    return (int16_t)rounded_mv;
}
