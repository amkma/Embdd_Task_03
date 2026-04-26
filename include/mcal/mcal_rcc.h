#ifndef MCAL_RCC_H
#define MCAL_RCC_H

#include "stm32f401xx.h"

typedef enum
{
    RCC_GPIOA = 0,
    RCC_GPIOB = 1,
    RCC_GPIOC = 2
} RCC_GpioPort;

void rcc_enable_gpio(RCC_GpioPort port);
void rcc_enable_gpio_port(GPIO_TypeDef *port);
void rcc_enable_dma2(void);
void rcc_enable_adc1(void);
void rcc_enable_tim3(void);
uint32_t rcc_get_pclk1_hz(void);
uint32_t rcc_get_pclk2_hz(void);
uint32_t rcc_get_tim3_clock_hz(void);

#endif
