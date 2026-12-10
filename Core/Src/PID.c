
#include "PID.h"

// PID??
float Kp = 6.0f;
float Ki = 0.0f;
float Kd = 0.0f;
//omg
// ????
static float last_error = 0.0f;
static float integral = 0.0f;
static int first_run = 1;

float PID_Calculate(float error)
{
    float P;
    float I;
    float D;
    float output;

    float dt = 0.01f;

   
    P = Kp * error;

    
    integral += error * dt;

 
    if (integral > 10.0f)
        integral = 10.0f;

    if (integral < -10.0f)
        integral = -10.0f;

    I = Ki * integral;


    if (first_run)
    {
        D = 0.0f;
        first_run = 0;
    }
    else
    {
        D = Kd * (error - last_error) / dt;
    }

    
    last_error = error;

  
    output = P + I + D;

    return output;
}

void PID_Reset(void)
{
    last_error = 0.0f;
    integral = 0.0f;
    first_run = 1;
}
