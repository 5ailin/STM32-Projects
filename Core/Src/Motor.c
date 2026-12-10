#include "Motor.h"
#include "tim.h"

void Motor_Init(void)
{
   //关闭
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);

    // 2. A方向
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, GPIO_PIN_RESET);

    // 3. B方向
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_RESET);

    // 4. 00
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 0);

    // 5. 启动
    if (HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1) != HAL_OK)
        Error_Handler();

    if (HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2) != HAL_OK)
        Error_Handler();

    // 6. ?????
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);
}
void Motor_SetPWM(float pwm_A, float pwm_B)
{
    uint32_t arr;
    uint32_t ccr_A;
    uint32_t ccr_B;

 
    if (pwm_A > 100.0f) pwm_A = 100.0f;
    if (pwm_A < 0.0f)   pwm_A = 0.0f;

    if (pwm_B > 100.0f) pwm_B = 100.0f;
    if (pwm_B < 0.0f)   pwm_B = 0.0f;

    // 读取arr
    arr = __HAL_TIM_GET_AUTORELOAD(&htim4);

    // 3. 设置
    ccr_A = (uint32_t)((arr + 1U) * pwm_A / 100.0f);
    ccr_B = (uint32_t)((arr + 1U) * pwm_B / 100.0f);

    // 4. 
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, ccr_A);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, ccr_B);
}
void Motor_Stop(void)
{
    Motor_SetPWM(0.0f, 0.0f);
}