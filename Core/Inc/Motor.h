#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"
//初始化
void Motor_Init(void);
//pwm占空比
// ???????PWM???
void Motor_SetPWM(float pwm_A, float pwm_B);

//stop
void Motor_Stop(void);

#endif