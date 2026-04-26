#include "mcal_gpio.h"

static void write_two_bit_field(volatile uint32_t *reg, uint8_t pin, uint32_t value)
{
    const uint32_t shift = (uint32_t)pin * 2UL;
    const uint32_t mask = 0x3UL << shift;
    *reg = (*reg & ~mask) | ((value & 0x3UL) << shift);
}

void gpio_configure_pin(GPIO_TypeDef *port,
                        uint8_t pin,
                        GPIO_Mode mode,
                        GPIO_OutputType output_type,
                        GPIO_OutputSpeed speed,
                        GPIO_Pull pull,
                        uint8_t alternate_function)
{
    write_two_bit_field(&port->MODER, pin, (uint32_t)mode);
    write_two_bit_field(&port->OSPEEDR, pin, (uint32_t)speed);
    write_two_bit_field(&port->PUPDR, pin, (uint32_t)pull);

    if (output_type == GPIO_OTYPE_OPEN_DRAIN)
    {
        port->OTYPER |= (1UL << pin);
    }
    else
    {
        port->OTYPER &= ~(1UL << pin);
    }

    if (mode == GPIO_MODE_ALTERNATE)
    {
        const uint8_t afr_index = (uint8_t)(pin / 8U);
        const uint8_t afr_shift = (uint8_t)((pin % 8U) * 4U);
        const uint32_t afr_mask = 0xFUL << afr_shift;
        port->AFR[afr_index] = (port->AFR[afr_index] & ~afr_mask)
                             | (((uint32_t)alternate_function & 0xFUL) << afr_shift);
    }
}

void gpio_write_pin(GPIO_TypeDef *port, uint8_t pin, uint8_t value)
{
    if (value != 0U)
    {
        port->BSRR = (1UL << pin);
    }
    else
    {
        port->BSRR = (1UL << (pin + 16U));
    }
}

void gpio_toggle_pin(GPIO_TypeDef *port, uint8_t pin)
{
    if ((port->ODR & (1UL << pin)) == 0U)
    {
        gpio_write_pin(port, pin, 1U);
    }
    else
    {
        gpio_write_pin(port, pin, 0U);
    }
}

uint8_t gpio_read_pin(GPIO_TypeDef *port, uint8_t pin)
{
    return (uint8_t)((port->IDR >> pin) & 0x1UL);
}
