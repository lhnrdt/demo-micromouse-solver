#ifndef PID_H
#define PID_H

typedef struct
{
    float Kp;
    float Ki;
    float Kd;

    float errorSum;

    float lastError;
    unsigned long lastTimeInMicroseconds;

    float maxOutput;
    float minOutput;

} PIDController;

void PID_init(PIDController *pid, float Kp, float Ki, float Kd, float maxOutput, float minOutput);

float PID_update(PIDController *pid, float setPoint, float currentValue, unsigned long timeStampInMicroseconds);

void PID_resetIntegrator(PIDController *pid);


#endif /* PID_H */