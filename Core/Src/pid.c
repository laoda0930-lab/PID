/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : pid.c
  * @brief          : PID controller implementation
  ******************************************************************************
  */
/* USER CODE END Header */
#include "pid.h"

void PID_Init(PID_TypeDef *pid, float kp, float ki, float kd, float outMin, float outMax)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
    pid->target = 0.0f;
    pid->measured = 0.0f;
    pid->output = 0.0f;
    pid->integral = 0.0f;
    pid->lastError = 0.0f;
    pid->dTerm = 0.0f;
    pid->outMin = outMin;
    pid->outMax = outMax;
}

void PID_SetTunings(PID_TypeDef *pid, float kp, float ki, float kd)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
}

void PID_SetTarget(PID_TypeDef *pid, float target)
{
    pid->target = target;
}

/**
  * @brief  Compute one PID iteration.
  *         Anti-windup: integral accumulates only when output is not saturated.
  * @param  pid: pointer to PID controller instance
  * @param  dt:  time delta in seconds (e.g. 0.05f for 50ms)
  */
void PID_Compute(PID_TypeDef *pid, float dt)
{
    float error = pid->target - pid->measured;
    float P = pid->Kp * error;

    /* Anti-windup: only integrate when output is not clipped */
    if (pid->output < pid->outMax && pid->output > pid->outMin) {
        pid->integral += pid->Ki * error * dt;
    }

    float D = pid->Kd * (error - pid->lastError) / dt;
    pid->dTerm = D;   // save for debug display

    pid->output = P + pid->integral + D;

    /* Output limiter */
    if (pid->output > pid->outMax) pid->output = pid->outMax;
    if (pid->output < pid->outMin) pid->output = pid->outMin;

    pid->lastError = error;
}
