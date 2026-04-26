#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main(void);

void Reset_Handler(void);
void Default_Handler(void);
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) =
{
    (void (*)(void))(&_estack),
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0,
    0,
    0,
    0,
    SVC_Handler,
    DebugMon_Handler,
    0,
    PendSV_Handler,
    SysTick_Handler,

    Default_Handler, /* WWDG */
    Default_Handler, /* PVD */
    Default_Handler, /* TAMP_STAMP */
    Default_Handler, /* RTC_WKUP */
    Default_Handler, /* FLASH */
    Default_Handler, /* RCC */
    Default_Handler, /* EXTI0 */
    Default_Handler, /* EXTI1 */
    Default_Handler, /* EXTI2 */
    Default_Handler, /* EXTI3 */
    Default_Handler, /* EXTI4 */
    Default_Handler, /* DMA1_Stream0 */
    Default_Handler, /* DMA1_Stream1 */
    Default_Handler, /* DMA1_Stream2 */
    Default_Handler, /* DMA1_Stream3 */
    Default_Handler, /* DMA1_Stream4 */
    Default_Handler, /* DMA1_Stream5 */
    Default_Handler, /* DMA1_Stream6 */
    Default_Handler, /* ADC */
    0,
    0,
    0,
    0,
    Default_Handler, /* EXTI9_5 */
    Default_Handler, /* TIM1_BRK_TIM9 */
    Default_Handler, /* TIM1_UP_TIM10 */
    Default_Handler, /* TIM1_TRG_COM_TIM11 */
    Default_Handler, /* TIM1_CC */
    Default_Handler, /* TIM2 */
    Default_Handler, /* TIM3 */
    Default_Handler, /* TIM4 */
    Default_Handler, /* I2C1_EV */
    Default_Handler, /* I2C1_ER */
    Default_Handler, /* I2C2_EV */
    Default_Handler, /* I2C2_ER */
    Default_Handler, /* SPI1 */
    Default_Handler, /* SPI2 */
    Default_Handler, /* USART1 */
    Default_Handler, /* USART2 */
    0,
    Default_Handler, /* EXTI15_10 */
    Default_Handler, /* RTC_Alarm */
    Default_Handler, /* OTG_FS_WKUP */
    0,
    0,
    0,
    0,
    Default_Handler, /* DMA1_Stream7 */
    0,
    Default_Handler, /* SDIO */
    Default_Handler, /* TIM5 */
    Default_Handler, /* SPI3 */
    0,
    0,
    0,
    0,
    DMA2_Stream0_IRQHandler, /* DMA2_Stream0 */
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst++ = *src++;
    }

    dst = &_sbss;
    while (dst < &_ebss)
    {
        *dst++ = 0U;
    }

    (void)main();

    for (;;)
    {
    }
}

void Default_Handler(void)
{
    for (;;)
    {
    }
}
