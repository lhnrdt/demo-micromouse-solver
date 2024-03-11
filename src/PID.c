#include "PID.h"
#include "config.h"
#include "globalTimer.h"
#include "UART.h"

float basicFeedForward(float setPoint, float currentValue){
    return 0.0;
}

void PID_init(PIDController *pid, int ID, float Kp, float Ki, float Kd, float smoothing, float maxSetPointChangePerSecond, float maxOutput, float minOutput)
{
    pid->ID = ID;

    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
    
    pid->smoothing = smoothing;

    pid->lastSetPoint = 0.0;
    pid->maxSetPointChangePerSecond = maxSetPointChangePerSecond;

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
    long deltaTime = timeStamp - pid->lastTimeStamp; // Calculate the time difference in seconds
    pid->lastTimeStamp = timeStamp; // Update the last time stamp

    // Avoid division by zero
    if (deltaTime <= 0.0 || deltaTime > PID_MAX_DELTA_T)
    {
        return 0;
    }

    float deltaSeconds = (float)deltaTime * US_TO_SEC;
    float rampedSetPoint = setPoint; // Calculate the new set point
    
    if (pid->maxSetPointChangePerSecond > 0){
        // Limit the maximum change in set point
        float maxChange = pid->maxSetPointChangePerSecond * deltaSeconds; // Calculate the maximum change in set point
        if (setPoint - currentValue > maxChange)
        {
            rampedSetPoint = currentValue + maxChange;
            pid->errorSum = 0;
        }
        else if (setPoint - currentValue < -maxChange)
        {
            pid->errorSum = 0;
            rampedSetPoint = currentValue - maxChange;
        }
    }

    float error = rampedSetPoint - currentValue; // Calculate the error

    // Calculate the derivative error with smoothing
    float dError = pid->lastDError * pid->smoothing + (1 - pid->smoothing) * (error - pid->lastError) / deltaSeconds; 
    
    pid->lastError = error; // Update the last control value
    pid->lastDError = dError; // Update the last derivative error

    float feedForward = pid->feedForward(rampedSetPoint, currentValue); // Calculate the feed forward

    float output = feedForward + pid->Kp * error + pid->Ki * pid->errorSum + pid->Kd * dError; // Calculate the output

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
        pid->errorSum += error * deltaSeconds;
        if (pid->errorSum > pid->maxIntegral)
        {
            pid->errorSum = pid->maxIntegral;
        }
        else if (pid->errorSum < pid->minIntegral)
        {
            pid->errorSum = pid->minIntegral;
        }
    }


    // Print All PID data to the UART
    if (pid->ID == MOVEMENT_PID_ROTATION_LEFT_ID)
    //if (pid->ID == MOTORS_PID_LEFT_ID) 
    {
        UART_TX1(0x33);
        UART_TX1Float(setPoint);
        UART_TX1Float(rampedSetPoint);
        UART_TX1Float(currentValue);
        UART_TX1Float(dError);
        UART_TX1Float(output);
        UART_TX1(~0x33);
    }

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
}

void PID_setFeedForward(PIDController *pid, FeedForward feedForward)
{
    pid->feedForward = feedForward;
}