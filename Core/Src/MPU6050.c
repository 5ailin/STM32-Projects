#include "MPU6050.h"
#include "i2c.h"

static float gyro_z_offset = 0.0f;
static float yaw_angle = 0.0f;
uint8_t MPU6050_Init(void)
{
    uint8_t id = 0;
    uint8_t data = 0x00;

	
data = 0x00;

if (HAL_I2C_Mem_Write(
    &hi2c1,
    MPU6050_ADDR,
    0x1B,
    I2C_MEMADD_SIZE_8BIT,
    &data,
    1,
    100) != HAL_OK)
{
    return 0;
}
   
    if (HAL_I2C_Mem_Read(
        &hi2c1,
        MPU6050_ADDR,
        0x75,
        I2C_MEMADD_SIZE_8BIT,
        &id,
        1,
        100) != HAL_OK)
    {
        return 0;
    }

    if (id != 0x68)
        return 0;

    if (HAL_I2C_Mem_Write(
        &hi2c1,
        MPU6050_ADDR,
        0x6B,
        I2C_MEMADD_SIZE_8BIT,
        &data,
        1,
        100) != HAL_OK)
    {
        return 0;
    }

    HAL_Delay(100);

    return id;
}
HAL_StatusTypeDef MPU6050_ReadGyroZ(float *gyro_z)
{
    uint8_t data[2];
    int16_t raw;
    HAL_StatusTypeDef status;

    
    status = HAL_I2C_Mem_Read(
        &hi2c1,
        MPU6050_ADDR,
        0x47,
        I2C_MEMADD_SIZE_8BIT,
        data,
        2,
        100
    );

    if (status != HAL_OK)
        return status;

    
    raw = (int16_t)((data[0] << 8) | data[1]);

   
    *gyro_z = (float)raw / 131.0f - gyro_z_offset;

    return HAL_OK;
}
HAL_StatusTypeDef MPU6050_CalibrateGyroZ(void)
{
    uint16_t i;
    float sum = 0.0f;
    float sample = 0.0f;

    gyro_z_offset = 0.0f;

    for (i = 0; i < 500; i++)
    {
        if (MPU6050_ReadGyroZ(&sample) != HAL_OK)
        {
            return HAL_ERROR;
        }

        sum += sample;

        HAL_Delay(2);
    }

    gyro_z_offset = sum / 500.0f;

    return HAL_OK;
}
HAL_StatusTypeDef MPU6050_YawUpdate(float dt)
{
    float gyro_z;

    if (dt <= 0.0f)
        return HAL_ERROR;

    if (MPU6050_ReadGyroZ(&gyro_z) != HAL_OK)
        return HAL_ERROR;

    yaw_angle += gyro_z * dt;

    return HAL_OK;
}
float MPU6050_GetYaw(void)
{
    return yaw_angle;
}
void MPU6050_ResetYaw(void)
{
    yaw_angle = 0.0f;
}



