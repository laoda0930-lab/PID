/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : encoder.c
  * @brief          : External encoder EXTI pulse counting (PB8)
  *                   Uses direct register access for portability.
  ******************************************************************************
  */
/* USER CODE END Header */
#include "encoder.h"
#include "stm32f1xx.h"

static volatile uint32_t pulse_count = 0;

void Encoder_Init(void)
{
    /* ---- Enable clocks ---- */
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN;

    /* ---- PB8: input, pull-down ---- */
    GPIOB->CRH  = (GPIOB->CRH & ~0x0FU) | 0x08U;  /* CNF=10(pull), MODE=00(input) */
    GPIOB->ODR &= ~GPIO_ODR_ODR8;                  /* ODR low → pull-down */

    /* ---- EXTI8 mapped to PB8 ---- */
    AFIO->EXTICR[2] = (AFIO->EXTICR[2] & ~AFIO_EXTICR3_EXTI8) | AFIO_EXTICR3_EXTI8_PB;
    EXTI->RTSR |= EXTI_RTSR_TR8;                   /* rising-edge trigger */
    EXTI->IMR  |= EXTI_IMR_MR8;                    /* unmask */

    /* ---- NVIC ---- */
    NVIC_SetPriority(EXTI9_5_IRQn, 5);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}

void Encoder_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR8) {
        pulse_count++;
        EXTI->PR = EXTI_PR_PR8;                    /* write 1 to clear pending */
    }
}

uint32_t Encoder_GetPulse(void)
{
    uint32_t cnt;
    __disable_irq();
    cnt = pulse_count;
    pulse_count = 0;
    __enable_irq();
    return cnt;
}

float Encoder_GetSpeed(float dt)
{
    uint32_t pulses = Encoder_GetPulse();
    return (float)pulses / dt;   /* Hz — divide by PPR for RPM */
}
