#include "PID.h"
#include "config.h"
#include "timers.h"

void PID_init(PIDController *pid, float Kp, float Ki, float Kd, float smoothing, float maxOutput, float minOutput)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
    
    pid->smooothing = smoothing;

    pid->errorSum = 0.0;

    pid->lastError = 0.0;
    pid->lastDError = 0.0;
    pid->lastTime = 0;

    pid->maxIntegral = maxOutput / Ki * PID_INTEGRAL_MAX_FACTOR;
    pid->minIntegral = minOutput / Ki * PID_INTEGRAL_MAX_FACTOR;

    pid->maxOutput = maxOutput;
    pid->minOutput = minOutput;
}

float PID_update(PIDController *pid, float setPoint, float currentValue)
{
    float error = setPoint - currentValue;

    unsigned long timeStamp = timers_getTimeInUS();

    float deltaTime = (float)(timeStamp - pid->lastTime) / 1000000.0;
    pid->lastTime = timeStamp;

    // Avoid division by zero
    if (deltaTime <= 0.0)
    {
        return 0;
    }

    // Calculate derivative error with smoothing
    float dError = pid->lastDError * pid->smooothing + (1 - pid->smooothing) * (error - pid->lastError) / deltaTime;
    
    pid->lastError = error;
    pid->lastDError = dError;

    float output = pid->Kp * error + pid->Ki * pid->errorSum + pid->Kd * dError;

    if (output > pid->maxOutput)
    {
        output = pid->maxOutput;
    }
    else if (output < pid->minOutput)
    {
        output = pid->minOutput;
    }
    else
    {
        pid->errorSum += error * deltaTime;
        if (pid->errorSum > pid->maxIntegral)
        {
            pid->errorSum = pid->maxIntegral;
        }
        else if (pid->errorSum < pid->minIntegral)
        {
            pid->errorSum = pid->minIntegral;
        }
    }
    return output;
}

void PID_resetIntegrator(PIDController *pid)
{
    pid->errorSum = 0;
}