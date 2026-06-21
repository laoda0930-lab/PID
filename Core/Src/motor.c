/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : motor.c
  * @brief          : DRV8833 motor driver (TIM2 CH1 PWM + PA1 direction)
  *                   Uses direct register access for portability.
  ******************************************************************************
  */
/* USER CODE END Header */
#include "motor.h"
#include "stm32f1xx.h"

void Motor_Init(void)
{
    /* ---- Enable peripheral clocks ---- */
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;    /* TIM2 on APB1 */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;    /* GPIOA on APB2 */

    /* ---- PA0: TIM2_CH1, alt-function push-pull (CNF=10, MODE=11 => 0xB) ---- */
    GPIOA->CRL = (GPIOA->CRL & ~0x0FU) | 0x0BU;

    /* ---- PA1: GPIO output push-pull, 2 MHz (CNF=00, MODE=10 => 0x2) ---- */
    GPIOA->CRL = (GPIOA->CRL & ~0xF0U) | 0x20U;

    /* ---- TIM2: 8 MHz / 1 / 1000 = 8 kHz PWM ---- */
    TIM2->PSC = 0;                         /* no prescaler */
    TIM2->ARR = 999;                       /* period = 1000 ticks */
    TIM2->CCMR1 = TIM_CCMR1_OC1M_1 |       /* PWM mode 1 */
                  TIM_CCMR1_OC1M_2;
    TIM2->CCER  = TIM_CCER_CC1E;           /* CH1 output, active high */
    TIM2->EGR  |= TIM_EGR_UG;              /* force update to load shadow regs */
    TIM2->CR1   = TIM_CR1_CEN |            /* enable timer */
                  TIM_CR1_ARPE;            /* auto-reload preload */

    Motor_Stop();
}

void Motor_SetSpeed(int16_t speed)
{
    if (speed == 0) {
        Motor_Stop();
        return;
    }

    /* PA1 = 1 forward, 0 reverse */
    if (speed > 0) {
        GPIOA->BSRR = GPIO_BSRR_BS1;       /* set PA1 */
    } else {
        GPIOA->BSRR = GPIO_BSRR_BR1;       /* reset PA1 */
        speed = -(int16_t)speed;           /* absolute value for PWM */
    }

    if (speed > MOTOR_PWM_MAX) speed = MOTOR_PWM_MAX;
    TIM2->CCR1 = (uint16_t)speed;
}

void Motor_Stop(void)
{
    GPIOA->BSRR = GPIO_BSRR_BR1;           /* reset PA1 */
    TIM2->CCR1 = 0;
}
