#ifndef CORE_CM4_MIN_H
#define CORE_CM4_MIN_H

#include <stdint.h>

#define __IO volatile

typedef enum
{
    NonMaskableInt_IRQn = -14,
    HardFault_IRQn = -13,
    MemoryManagement_IRQn = -12,
    BusFault_IRQn = -11,
    UsageFault_IRQn = -10,
    SVCall_IRQn = -5,
    DebugMonitor_IRQn = -4,
    PendSV_IRQn = -2,
    SysTick_IRQn = -1,
    DMA2_Stream0_IRQn = 56
} IRQn_Type;

typedef struct
{
    __IO uint32_t ISER[8];
    uint32_t RESERVED0[24];
    __IO uint32_t ICER[8];
    uint32_t RESERVED1[24];
    __IO uint32_t ISPR[8];
    uint32_t RESERVED2[24];
    __IO uint32_t ICPR[8];
    uint32_t RESERVED3[24];
    __IO uint32_t IABR[8];
    uint32_t RESERVED4[56];
    __IO uint8_t IP[240];
} NVIC_Type;

typedef struct
{
    __IO uint32_t CTRL;
    __IO uint32_t LOAD;
    __IO uint32_t VAL;
    __IO uint32_t CALIB;
} SysTick_Type;

typedef struct
{
    __IO uint32_t CTRL;
    __IO uint32_t CYCCNT;
    __IO uint32_t CPICNT;
    __IO uint32_t EXCCNT;
    __IO uint32_t SLEEPCNT;
    __IO uint32_t LSUCNT;
    __IO uint32_t FOLDCNT;
    __IO uint32_t PCSR;
} DWT_Type;

typedef struct
{
    __IO uint32_t CPUID;
    __IO uint32_t ICSR;
    __IO uint32_t VTOR;
    __IO uint32_t AIRCR;
    __IO uint32_t SCR;
    __IO uint32_t CCR;
    __IO uint8_t SHP[12];
    __IO uint32_t SHCSR;
    __IO uint32_t CFSR;
    __IO uint32_t HFSR;
    __IO uint32_t DFSR;
    __IO uint32_t MMFAR;
    __IO uint32_t BFAR;
    __IO uint32_t AFSR;
    __IO uint32_t PFR[2];
    __IO uint32_t DFR;
    __IO uint32_t ADR;
    __IO uint32_t MMFR[4];
    __IO uint32_t ISAR[5];
} SCB_Type;

#define NVIC_BASE       (0xE000E100UL)
#define SCS_BASE        (0xE000E000UL)
#define DWT_BASE        (0xE0001000UL)
#define CoreDebug_BASE  (0xE000EDF0UL)

#define NVIC            ((NVIC_Type *)NVIC_BASE)
#define SysTick         ((SysTick_Type *)(SCS_BASE + 0x0010UL))
#define DWT             ((DWT_Type *)DWT_BASE)
#define SCB             ((SCB_Type *)(SCS_BASE + 0x0D00UL))

#define CoreDebug_DEMCR (*(volatile uint32_t *)(CoreDebug_BASE + 0x0CUL))
#define CoreDebug_DEMCR_TRCENA_Msk (1UL << 24)

#define SysTick_CTRL_ENABLE_Msk    (1UL << 0)
#define SysTick_CTRL_TICKINT_Msk   (1UL << 1)
#define SysTick_CTRL_CLKSOURCE_Msk (1UL << 2)

static inline void __enable_irq(void)
{
    __asm volatile ("cpsie i" ::: "memory");
}

static inline void __disable_irq(void)
{
    __asm volatile ("cpsid i" ::: "memory");
}

static inline void __WFI(void)
{
    __asm volatile ("wfi");
}

#endif
