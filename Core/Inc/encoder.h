/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : encoder.h
  * @brief          : External encoder pulse counting via EXTI
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __ENCODER_H
#define __ENCODER_H

#include <stdint.h>

void    Encoder_Init(void);
void    Encoder_IRQHandler(void);       /* call from EXTI9_5_IRQHandler */
uint32_t Encoder_GetPulse(void);        /* return & reset pulse count */
float   Encoder_GetSpeed(float dt);     /* pulses / dt → Hz */

#endif /* __ENCODER_H */
