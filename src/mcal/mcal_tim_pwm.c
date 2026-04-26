#include "mcal_tim_pwm.h"
#include "mcal_gpio.h"
#include "mcal_rcc.h"
#include "project_config.h"

#define TIM_CR1_CEN      (1UL << 0)
#define TIM_CR1_ARPE     (1UL << 7)
#define TIM_EGR_UG       (1UL << 0)
#define TIM_CCMR1_OC1PE  (1UL << 3)
#define TIM_CCMR1_OC1M_PWM1 (6UL << 4)
#define TIM_CCER_CC1E    (1UL << 0)

static uint32_t g_tim3_arr_plus_one = 1U;

void tim3_pwm_ch1_init(uint32_t timer_clock_hz, uint32_t pwm_frequency_hz)
{
    rcc_enable_gpio(RCC_GPIOA);
    rcc_enable_tim3();

    gpio_configure_pin(FAN_PWM_GPIO_PORT,
                       FAN_PWM_GPIO_PIN,
                       GPIO_MODE_ALTERNATE,
                       GPIO_OTYPE_PUSH_PULL,
                       GPIO_SPEED_HIGH,
                       GPIO_PULL_NONE,
                       FAN_PWM_GPIO_AF);

    uint32_t prescaler = 0U;
    uint32_t arr_plus_one = timer_clock_hz / pwm_frequency_hz;

    while ((arr_plus_one > 65536UL) && (prescaler < 65535UL))
    {
        prescaler++;
        arr_plus_one = timer_clock_hz / ((prescaler + 1UL) * pwm_frequency_hz);
    }

    if (arr_plus_one == 0U)
    {
        arr_plus_one = 1U;
    }

    g_tim3_arr_plus_one = arr_plus_one;

    TIM3->CR1 = 0U;
    TIM3->PSC = prescaler;
    TIM3->ARR = arr_plus_one - 1U;
    TIM3->CCR1 = 0U;
    TIM3->CCMR1 = TIM_CCMR1_OC1PE | TIM_CCMR1_OC1M_PWM1;
    TIM3->CCER = TIM_CCER_CC1E;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;
}

void tim3_pwm_ch1_set_duty_percent(uint8_t duty_percent)
{
    if (duty_percent > 100U)
    {
        duty_percent = 100U;
    }

    TIM3->CCR1 = (g_tim3_arr_plus_one * (uint32_t)duty_percent) / 100UL;
}
