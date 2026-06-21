/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : pid.h
  * @brief          : PID controller header
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __PID_H
#define __PID_H

#include <stdint.h>

typedef struct {
    float Kp, Ki, Kd;
    float target;
    float measured;
    float output;
    float integral;
    float lastError;
    float dTerm;           /* last D-term for debug display */
    float outMin, outMax;
} PID_TypeDef;

void PID_Init(PID_TypeDef *pid, float kp, float ki, float kd, float outMin, float outMax);
void PID_SetTunings(PID_TypeDef *pid, float kp, float ki, float kd);
void PID_SetTarget(PID_TypeDef *pid, float target);
void PID_Compute(PID_TypeDef *pid, float dt);

#endif /* __PID_H */
