/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : motor.h
  * @brief          : DRV8833 motor driver header (PWM + direction)
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __MOTOR_H
#define __MOTOR_H

#include <stdint.h>

#define MOTOR_PWM_MAX   999   /* matches TIM2 ARR */
#define MOTOR_PWM_MIN     0

void Motor_Init(void);
void Motor_SetSpeed(int16_t speed);   /* -999 ~ 999, negative = reverse */
void Motor_Stop(void);

#endif /* __MOTOR_H */
