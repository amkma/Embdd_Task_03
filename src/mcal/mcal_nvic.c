#include "mcal_nvic.h"

void nvic_enable_irq(IRQn_Type irq)
{
    if ((int32_t)irq >= 0)
    {
        const uint32_t irq_number = (uint32_t)irq;
        NVIC->ISER[irq_number >> 5U] = (1UL << (irq_number & 0x1FU));
    }
}

void nvic_disable_irq(IRQn_Type irq)
{
    if ((int32_t)irq >= 0)
    {
        const uint32_t irq_number = (uint32_t)irq;
        NVIC->ICER[irq_number >> 5U] = (1UL << (irq_number & 0x1FU));
    }
}

void nvic_set_priority(IRQn_Type irq, uint8_t priority)
{
    if ((int32_t)irq >= 0)
    {
        NVIC->IP[(uint32_t)irq] = (uint8_t)(priority << 4U);
    }
}
