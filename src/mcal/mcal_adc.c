#include "mcal_adc.h"
#include "mcal_dma.h"
#include "mcal_gpio.h"
#include "mcal_rcc.h"
#include "mcal_systick.h"
#include "project_config.h"

#define ADC_CR2_ADON      (1UL << 0)
#define ADC_CR2_CONT      (1UL << 1)
#define ADC_CR2_DMA       (1UL << 8)
#define ADC_CR2_DDS       (1UL << 9)
#define ADC_CR2_SWSTART   (1UL << 30)

#define ADC_SMPR_SAMPLE_480_CYCLES (7UL)
#define ADC_CCR_ADCPRE_DIV8        (3UL << 16)

static volatile uint16_t *g_adc1_sample_buffer;
static adc_sample_callback_t g_adc1_sample_callback;

static void adc1_dma_transfer_complete(void *context)
{
    (void)context;

    if ((g_adc1_sample_buffer != 0) && (g_adc1_sample_callback != 0))
    {
        g_adc1_sample_callback(*g_adc1_sample_buffer);
    }
}

void adc1_init_continuous_dma(uint8_t channel,
                              volatile uint16_t *sample_buffer,
                              adc_sample_callback_t callback)
{
    rcc_enable_gpio(RCC_GPIOA);
    rcc_enable_dma2();
    rcc_enable_adc1();

    gpio_configure_pin(LM35_GPIO_PORT,
                       LM35_GPIO_PIN,
                       GPIO_MODE_ANALOG,
                       GPIO_OTYPE_PUSH_PULL,
                       GPIO_SPEED_LOW,
                       GPIO_PULL_NONE,
                       0U);

    g_adc1_sample_buffer = sample_buffer;
    g_adc1_sample_callback = callback;

    ADC1->CR2 = 0U;
    ADC1->CR1 = 0U;

    ADC_COMMON->CCR &= ~(3UL << 16);
    ADC_COMMON->CCR |= ADC_CCR_ADCPRE_DIV8;

    if (channel <= 9U)
    {
        const uint32_t shift = (uint32_t)channel * 3UL;
        ADC1->SMPR2 = (ADC1->SMPR2 & ~(7UL << shift))
                    | (ADC_SMPR_SAMPLE_480_CYCLES << shift);
    }
    else
    {
        const uint32_t shift = ((uint32_t)channel - 10UL) * 3UL;
        ADC1->SMPR1 = (ADC1->SMPR1 & ~(7UL << shift))
                    | (ADC_SMPR_SAMPLE_480_CYCLES << shift);
    }

    ADC1->SQR1 = 0U;
    ADC1->SQR2 = 0U;
    ADC1->SQR3 = (uint32_t)channel & 0x1FUL;

    DMA_StreamConfig dma_config = {
        .peripheral_address = &ADC1->DR,
        .memory_address = sample_buffer,
        .length = 1U,
        .channel = 0U,
        .memory_increment = 0U,
        .circular_mode = 1U,
        .transfer_complete_callback = adc1_dma_transfer_complete,
        .transfer_error_callback = 0,
        .callback_context = 0
    };
    dma2_stream0_configure_peripheral_to_memory_halfword(&dma_config);

    ADC1->CR2 = ADC_CR2_CONT | ADC_CR2_DMA | ADC_CR2_DDS;
}

void adc1_start(void)
{
    dma2_stream0_enable();
    ADC1->CR2 |= ADC_CR2_ADON;
    delay_us(5U);
    ADC1->CR2 |= ADC_CR2_SWSTART;
}

void adc1_stop(void)
{
    ADC1->CR2 &= ~ADC_CR2_ADON;
    dma2_stream0_disable();
}
