#include "Trace.h"

uint8_t Read_Tracking_8(void)
{
    uint8_t value = 0;

    if (HAL_GPIO_ReadPin(x1_GPIO_Port, x1_Pin) == GPIO_PIN_RESET)
        value |= (1U << 0);

    if (HAL_GPIO_ReadPin(x2_GPIO_Port, x2_Pin) == GPIO_PIN_RESET)
        value |= (1U << 1);

    if (HAL_GPIO_ReadPin(x3_GPIO_Port, x3_Pin) == GPIO_PIN_RESET)
        value |= (1U << 2);

    if (HAL_GPIO_ReadPin(x4_GPIO_Port, x4_Pin) == GPIO_PIN_RESET)
        value |= (1U << 3);

    if (HAL_GPIO_ReadPin(x5_GPIO_Port, x5_Pin) == GPIO_PIN_RESET)
        value |= (1U << 4);

    if (HAL_GPIO_ReadPin(x6_GPIO_Port, x6_Pin) == GPIO_PIN_RESET)
        value |= (1U << 5);

    if (HAL_GPIO_ReadPin(x7_GPIO_Port, x7_Pin) == GPIO_PIN_RESET)
        value |= (1U << 6);

    if (HAL_GPIO_ReadPin(x8_GPIO_Port, x8_Pin) == GPIO_PIN_RESET)
        value |= (1U << 7);

    return value;
}

float Trace_Action(void)
{
    uint8_t value = Read_Tracking_8();

    int z = 0;
    int weighted_All = 0;
    float position = 0.0f;

    // ??8????
    for (int i = 0; i < 8; i++)
    {
        // ???i????1
        if ((value >> i) & 1U)
        {
            weighted_All += (i + 1);
            z++;
        }
    }

    // ?????????
    if (z > 0)
    {
        position = (float)weighted_All / z;
    }
    else
    {
        position = 0.0f;
    }

    return position;
}
