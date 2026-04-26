#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H

#include <stdint.h>
#include "stm32f401xx.h"

#define SYSTEM_CORE_CLOCK_HZ      (16000000UL)

#define LM35_ADC_CHANNEL          (0U)
#define LM35_GPIO_PORT            GPIOA
#define LM35_GPIO_PIN             (0U)
#define LM35_VREF_MV              (3300U)

#define FAN_PWM_TIMER             TIM3
#define FAN_PWM_GPIO_PORT         GPIOA
#define FAN_PWM_GPIO_PIN          (6U)
#define FAN_PWM_GPIO_AF           (2U)
#define FAN_PWM_FREQUENCY_HZ      (20000U)

#define LCD1602_RS_PORT           GPIOB
#define LCD1602_RS_PIN            (0U)
#define LCD1602_EN_PORT           GPIOB
#define LCD1602_EN_PIN            (1U)
#define LCD1602_D4_PORT           GPIOB
#define LCD1602_D4_PIN            (4U)
#define LCD1602_D5_PORT           GPIOB
#define LCD1602_D5_PIN            (5U)
#define LCD1602_D6_PORT           GPIOB
#define LCD1602_D6_PIN            (6U)
#define LCD1602_D7_PORT           GPIOB
#define LCD1602_D7_PIN            (7U)

#define ALARM_LED_PORT            GPIOA
#define ALARM_LED_PIN             (5U)
#define ALARM_LED_ACTIVE_HIGH     (1U)

#define TEMP_IDLE_THRESHOLD_TENTHS       (250)
#define TEMP_SPEED_66_THRESHOLD_TENTHS   (300)
#define TEMP_SPEED_100_THRESHOLD_TENTHS  (350)
#define TEMP_OVERHEAT_THRESHOLD_TENTHS   (400)

#endif
