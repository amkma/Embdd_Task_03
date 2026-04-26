#ifndef MCAL_GPIO_H
#define MCAL_GPIO_H

#include <stdint.h>
#include "stm32f401xx.h"

typedef enum
{
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_ALTERNATE = 2,
    GPIO_MODE_ANALOG = 3
} GPIO_Mode;

typedef enum
{
    GPIO_OTYPE_PUSH_PULL = 0,
    GPIO_OTYPE_OPEN_DRAIN = 1
} GPIO_OutputType;

typedef enum
{
    GPIO_SPEED_LOW = 0,
    GPIO_SPEED_MEDIUM = 1,
    GPIO_SPEED_HIGH = 2,
    GPIO_SPEED_VERY_HIGH = 3
} GPIO_OutputSpeed;

typedef enum
{
    GPIO_PULL_NONE = 0,
    GPIO_PULL_UP = 1,
    GPIO_PULL_DOWN = 2
} GPIO_Pull;

void gpio_configure_pin(GPIO_TypeDef *port,
                        uint8_t pin,
                        GPIO_Mode mode,
                        GPIO_OutputType output_type,
                        GPIO_OutputSpeed speed,
                        GPIO_Pull pull,
                        uint8_t alternate_function);

void gpio_write_pin(GPIO_TypeDef *port, uint8_t pin, uint8_t value);
void gpio_toggle_pin(GPIO_TypeDef *port, uint8_t pin);
uint8_t gpio_read_pin(GPIO_TypeDef *port, uint8_t pin);

#endif
