#include "mcal_rcc.h"
#include "project_config.h"

#define RCC_AHB1ENR_DMA2EN  (1UL << 22)
#define RCC_APB1ENR_TIM3EN  (1UL << 1)
#define RCC_APB2ENR_ADC1EN  (1UL << 8)

void rcc_enable_gpio(RCC_GpioPort port)
{
    RCC->AHB1ENR |= (1UL << (uint32_t)port);
    (void)RCC->AHB1ENR;
}

void rcc_enable_gpio_port(GPIO_TypeDef *port)
{
    if (port == GPIOA)
    {
        rcc_enable_gpio(RCC_GPIOA);
    }
    else if (port == GPIOB)
    {
        rcc_enable_gpio(RCC_GPIOB);
    }
    else if (port == GPIOC)
    {
        rcc_enable_gpio(RCC_GPIOC);
    }
    else
    {
    }
}

void rcc_enable_dma2(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;
    (void)RCC->AHB1ENR;
}

void rcc_enable_adc1(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    (void)RCC->APB2ENR;
}

void rcc_enable_tim3(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    (void)RCC->APB1ENR;
}

uint32_t rcc_get_pclk1_hz(void)
{
    return SYSTEM_CORE_CLOCK_HZ;
}

uint32_t rcc_get_pclk2_hz(void)
{
    return SYSTEM_CORE_CLOCK_HZ;
}

uint32_t rcc_get_tim3_clock_hz(void)
{
    return rcc_get_pclk1_hz();
}
