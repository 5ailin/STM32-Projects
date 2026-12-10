
#include "main.h"
#include "Straight.h"
#include "Motor.h"
#include "MPU6050.h"
#include "YawPID.h"
#include "Trace.h"
#define BASE_PWM 20.0f
#define BEEP_ON()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET)
#define BEEP_OFF()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET)



static YawPID_t yaw_pid;

static float yaw_output = 0.0f;
static float dt = 0.0f;

static uint32_t last_tick = 0;
static uint32_t now_tick = 0;


// ???
void Straight_Init(void)
{
    Motor_Init();
    Motor_Stop();

    if (MPU6050_Init() != 0x68)
        Error_Handler();

    if (MPU6050_CalibrateGyroZ() != HAL_OK)
        Error_Handler();

    MPU6050_ResetYaw();

    YawPID_Init(&yaw_pid);

    // ??????
    yaw_pid.output_max = 8.0f;
    yaw_pid.output_min = -8.0f;

    last_tick = HAL_GetTick();
}


// ????
void Straight_Run(void)
{
    // 1.
	if(Read_Tracking_8() != 0)
	{
		Motor_Stop();
		BEEP_ON();
		HAL_Delay(1000);
       
	}

    now_tick = HAL_GetTick();

    dt = (float)(now_tick - last_tick) / 1000.0f;

    last_tick = now_tick;

    if (dt <= 0.0f || dt > 0.1f)
    {
        Motor_Stop();
        return;
    }

    // 2. ??????
    if (MPU6050_YawUpdate(dt) != HAL_OK)
    {
        Motor_Stop();
        return;
    }

    // 3. PID??
    yaw_output = YawPID_Calculate(
        &yaw_pid,
        0.0f,
        MPU6050_GetYaw(),
        dt
    );

    // 4. ??????
    Motor_SetPWM(
        BASE_PWM - yaw_output,
        BASE_PWM + yaw_output
    );
}

