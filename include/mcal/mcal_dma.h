#ifndef MCAL_DMA_H
#define MCAL_DMA_H

#include <stddef.h>
#include <stdint.h>
#include "stm32f401xx.h"

typedef void (*dma_callback_t)(void *context);

typedef struct
{
    volatile const void *peripheral_address;
    volatile void *memory_address;
    uint16_t length;
    uint8_t channel;
    uint8_t memory_increment;
    uint8_t circular_mode;
    dma_callback_t transfer_complete_callback;
    dma_callback_t transfer_error_callback;
    void *callback_context;
} DMA_StreamConfig;

void dma2_stream0_configure_peripheral_to_memory_halfword(const DMA_StreamConfig *config);
void dma2_stream0_enable(void);
void dma2_stream0_disable(void);

#endif
