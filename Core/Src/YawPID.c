#include "YawPID.h"
void YawPID_Init(YawPID_t *pid)
{
	 // PID参数
    pid->Kp = 1.0f;
    pid->Ki = 0.0f;
    pid->Kd = 0.0f;

    // 历史状态
    pid->integral = 0.0f;
    pid->last_error = 0.0f;

    // 限制幅度
    pid->output_max = 8.0f;
    pid->output_min = -8.0f;
}
float YawPID_Calculate(
    YawPID_t *pid,
    float target,
    float current,
    float dt)
{
    float error;
    float P;
    float I;
    float D;
    float output;

    //时间异常
    if (dt <= 0.0f)
        return 0.0f;

    // 1. 计算误差
    error = target - current;

    // 2. 比例
    P = pid->Kp * error;

    // 3. i积分
    pid->integral += error * dt;

    // 限制幅度
    if (pid->integral > 10.0f)
        pid->integral = 10.0f;

    if (pid->integral < -10.0f)
        pid->integral = -10.0f;

    I = pid->Ki * pid->integral;

    // 4. 微分
    D = pid->Kd *
        (error - pid->last_error) / dt;

    // 5. 保存这次误差
    pid->last_error = error;

    // 6. 计算PID输出
    output = P + I + D;

    // 7.输出限幅
    if (output > pid->output_max)
        output = pid->output_max;

    if (output < pid->output_min)
        output = pid->output_min;

    return output;
}

// 重置PID。
void YawPID_Reset(YawPID_t *pid)
{
    pid->integral = 0.0f;
    pid->last_error = 0.0f;
}