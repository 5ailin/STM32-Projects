#ifndef MPU6050_H
#define MPU6050_H

#include "main.h"

#define MPU6050_ADDR (0x68 << 1)

uint8_t MPU6050_Init(void);

HAL_StatusTypeDef MPU6050_ReadGyroZ(float *gyro_z);

HAL_StatusTypeDef MPU6050_CalibrateGyroZ(void);

HAL_StatusTypeDef MPU6050_YawUpdate(float dt); //读取角度并更新

float MPU6050_GetYaw(void);//获取当前角度

void MPU6050_ResetYaw(void);//清0















#endif