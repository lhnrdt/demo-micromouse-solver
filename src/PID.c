#include "PID.h"

void PID_init(PIDController *pid, float Kp, float Ki, float Kd, float maxOutput, float minOutput)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->errorSum = 0;

    pid->lastError = 0;
    pid->lastTimeInMicroseconds = 0;

    pid->maxOutput = maxOutput;
    pid->minOutput = minOutput;
}

float PID_update(PIDController *pid, float setPoint, float currentValue, unsigned long timeStampInMicroseconds)
{
    float error = setPoint - currentValue;

    float deltaTime = (timeStampInMicroseconds - pid->lastTimeInMicroseconds) / 1000000.0;
    pid->lastTimeInMicroseconds = timeStampInMicroseconds;

    if (deltaTime <= 0)
    {
        return 0;
    }

    float dError = (error - pid->lastError) / deltaTime;
    pid->lastError = error;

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
    }
    return output;
}

void PID_resetIntegrator(PIDController *pid)
{
    pid->errorSum = 0;
}