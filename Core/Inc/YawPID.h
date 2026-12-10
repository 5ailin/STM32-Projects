#ifndef YAW_PID_H
#define YAW_PID_H

// 航向角pid参数
typedef struct
{
    float Kp;
    float Ki;
    float Kd;

    float integral;
    float last_error;

    float output_max;
    float output_min;

} YawPID_t;

// 初始化
void YawPID_Init(YawPID_t *pid);

// 计算pid输出
float YawPID_Calculate(
    YawPID_t *pid,
    float target,
    float current,
    float dt
);

// 重置
void YawPID_Reset(YawPID_t *pid);

#endif