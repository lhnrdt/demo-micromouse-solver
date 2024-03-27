#include "PID.h"
#include "config.h"
#include "globalTimer.h"

float basicFeedForward(float setPoint, float currentValue)
{
    return 0.0;
}

void PID_init(PIDController *pid, int ID, float Kp, float Ki, float Kd, float smoothing, float maxSetPointChangePerSecond, float maxOutput, float minOutput)
{
    pid->ID = ID;
    pid->wasReset = 1;

    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->smoothing = smoothing;

    pid->maxSetPointChangePerSecond = maxSetPointChangePerSecond;
    pid->setPoint = 0.0;

    pid->lastTimeStamp = globalTimer_getTimeInUS();
    pid->lastError = 0.0;
    pid->lastDError = 0.0;
    pid->errorSum = 0.0;

    pid->maxIntegral = maxOutput / Ki * PID_INTEGRAL_MAX_FACTOR;
    pid->minIntegral = minOutput / Ki * PID_INTEGRAL_MAX_FACTOR;

    pid->maxOutput = maxOutput;
    pid->minOutput = minOutput;

    pid->feedForward = &basicFeedForward;
}

float PID_update(PIDController *pid, float setPoint, float currentValue)
{

    unsigned long timeStamp = globalTimer_getTimeInUS(); // Get the current time in microseconds
    long deltaTime = timeStamp - pid->lastTimeStamp;     // Calculate the time difference in seconds
    pid->lastTimeStamp = timeStamp;                      // Update the last time stamp

    // skip the first update to prevent large derivative error
    if (deltaTime <= 0.0 || deltaTime > PID_MAX_DELTA_T || pid->wasReset)
    {
        pid->wasReset = 0;
        return 0;
    }

    float deltaSeconds = (float)deltaTime * US_TO_SEC;

    if (pid->maxSetPointChangePerSecond > 0)
    {
        // Limit the maximum change in set point
        float maxChange = pid->maxSetPointChangePerSecond * deltaSeconds; // Calculate the maximum change in set point
        if (setPoint - pid->setPoint > maxChange)
        {
            pid->setPoint += maxChange;
        }
        else if (setPoint - pid->setPoint < -maxChange)
        {
            pid->setPoint -= maxChange;
        }
        else
        {
            pid->setPoint = setPoint;
        }
    }
    else
    {
        pid->setPoint = setPoint;
    }

    float error = pid->setPoint - currentValue; // Calculate the error
    float dError = 0;
    float iError = 0;

    // Calculate the derivative error with smoothing
    dError = pid->lastDError * pid->smoothing + (1 - pid->smoothing) * (error - pid->lastError) / deltaSeconds;
    // Calculate the integral error
    iError = pid->errorSum + error * deltaSeconds;

    float feedForward = pid->feedForward(pid->setPoint, currentValue); // Calculate the feed forward

    float output = feedForward + pid->Kp * error + pid->Ki * iError + pid->Kd * dError; // Calculate the output

    // Limit the output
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
        // Update the integral error if the output is within the limits
        pid->errorSum = iError;
        if (pid->errorSum > pid->maxIntegral)
        {
            pid->errorSum = pid->maxIntegral;
        }
        else if (pid->errorSum < pid->minIntegral)
        {
            pid->errorSum = pid->minIntegral;
        }
    }

    // Store
    pid->lastError = error;   // Update the last control value
    pid->lastDError = dError; // Update the last derivative error

    return output;
}

void PID_resetIntegrator(PIDController *pid)
{
    pid->errorSum = 0;
}

void PID_resetDerivative(PIDController *pid)
{
    pid->lastError = 0;
    pid->lastDError = 0;
}

void PID_reset(PIDController *pid)
{
    PID_resetIntegrator(pid);
    PID_resetDerivative(pid);
    pid->lastTimeStamp = 0; // Reset the last time stamp
    pid->setPoint = 0.0;
    pid->wasReset = 1;
}

void PID_setFeedForward(PIDController *pid, FeedForward feedForward)
{
    pid->feedForward = feedForward;
}