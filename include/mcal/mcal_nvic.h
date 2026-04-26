#ifndef MCAL_NVIC_H
#define MCAL_NVIC_H

#include <stdint.h>
#include "core_cm4_min.h"

void nvic_enable_irq(IRQn_Type irq);
void nvic_disable_irq(IRQn_Type irq);
void nvic_set_priority(IRQn_Type irq, uint8_t priority);

#endif
