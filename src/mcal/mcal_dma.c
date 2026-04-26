#include "mcal_dma.h"
#include "mcal_nvic.h"

#define DMA_SXCR_EN       (1UL << 0)
#define DMA_SXCR_DMEIE    (1UL << 1)
#define DMA_SXCR_TEIE     (1UL << 2)
#define DMA_SXCR_TCIE     (1UL << 4)
#define DMA_SXCR_CIRC     (1UL << 8)
#define DMA_SXCR_MINC     (1UL << 10)
#define DMA_SXCR_PSIZE_16 (1UL << 11)
#define DMA_SXCR_MSIZE_16 (1UL << 13)
#define DMA_SXCR_PL_HIGH  (2UL << 16)
#define DMA_SXCR_CHSEL_SHIFT (25U)

#define DMA_LISR_TEIF0    (1UL << 3)
#define DMA_LISR_DMEIF0   (1UL << 2)
#define DMA_LISR_FEIF0    (1UL << 0)
#define DMA_LISR_TCIF0    (1UL << 5)
#define DMA_LIFCR_CLEAR_STREAM0 (0x3DUL)

static dma_callback_t g_stream0_tc_callback;
static dma_callback_t g_stream0_error_callback;
static void *g_stream0_context;

void dma2_stream0_disable(void)
{
    DMA2->STREAM[0].CR &= ~DMA_SXCR_EN;
    while ((DMA2->STREAM[0].CR & DMA_SXCR_EN) != 0U)
    {
    }
}

void dma2_stream0_configure_peripheral_to_memory_halfword(const DMA_StreamConfig *config)
{
    dma2_stream0_disable();

    DMA2->LIFCR = DMA_LIFCR_CLEAR_STREAM0;

    DMA2->STREAM[0].PAR = (uint32_t)config->peripheral_address;
    DMA2->STREAM[0].M0AR = (uint32_t)config->memory_address;
    DMA2->STREAM[0].NDTR = config->length;
    DMA2->STREAM[0].FCR = 0U;

    uint32_t cr = DMA_SXCR_PSIZE_16
                | DMA_SXCR_MSIZE_16
                | DMA_SXCR_PL_HIGH
                | DMA_SXCR_TCIE
                | DMA_SXCR_TEIE
                | DMA_SXCR_DMEIE
                | (((uint32_t)config->channel & 0x7UL) << DMA_SXCR_CHSEL_SHIFT);

    if (config->memory_increment != 0U)
    {
        cr |= DMA_SXCR_MINC;
    }

    if (config->circular_mode != 0U)
    {
        cr |= DMA_SXCR_CIRC;
    }

    DMA2->STREAM[0].CR = cr;

    g_stream0_tc_callback = config->transfer_complete_callback;
    g_stream0_error_callback = config->transfer_error_callback;
    g_stream0_context = config->callback_context;

    nvic_set_priority(DMA2_Stream0_IRQn, 3U);
    nvic_enable_irq(DMA2_Stream0_IRQn);
}

void dma2_stream0_enable(void)
{
    DMA2->STREAM[0].CR |= DMA_SXCR_EN;
}

void DMA2_Stream0_IRQHandler(void)
{
    const uint32_t status = DMA2->LISR;
    DMA2->LIFCR = DMA_LIFCR_CLEAR_STREAM0;

    if ((status & (DMA_LISR_TEIF0 | DMA_LISR_DMEIF0 | DMA_LISR_FEIF0)) != 0U)
    {
        if (g_stream0_error_callback != 0)
        {
            g_stream0_error_callback(g_stream0_context);
        }
        return;
    }

    if ((status & DMA_LISR_TCIF0) != 0U)
    {
        if (g_stream0_tc_callback != 0)
        {
            g_stream0_tc_callback(g_stream0_context);
        }
    }
}
