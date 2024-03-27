#ifndef PID_H
#define PID_H

typedef float (*FeedForward)(float setPoint, float currentValue);

/**
 * PID Controller struct
 */
typedef struct
{
    float Kp; // Proportional gain constant
    float Ki; // Integral gain constant
    float Kd; // Derivative gain constant

    float smoothing; // Smoothing factor for dError

    float maxSetPointChangePerSecond; // Max set point change
    float setPoint;                   // Set point

    unsigned long lastTimeStamp; // Last time in microseconds
    float lastError;             // Last control value
    float lastDError;            // Last derivative error
    float errorSum;              // Sum of errors

    float maxIntegral; // Max integral
    float minIntegral; // Min integral

    float maxOutput; // Max output
    float minOutput; // Min output

    int ID;       // ID
    int wasReset; // Was reset

    FeedForward feedForward; // Feed forward function

} PIDController;

/**
 * Initializes the PID controller
 * @param pid PID controller
 * @param Kp Proportional gain constant
 * @param Ki Integral gain constant
 * @param smoothing factor for dError
 * @param Kd Derivative gain constant
 * @param maxOutput Max output
 * @param minOutput Min output
 */
void PID_init(PIDController *pid, int ID, float Kp, float Ki, float Kd, float smoothing, float maxSetPointChangePerSecond, float maxOutput, float minOutput);

/**
 * Updates the PID controller
 * @param pid PID controller
 * @param setPoint Set point
 * @param currentValue Current value
 * @return The output
 */
float PID_update(PIDController *pid, float setPoint, float currentValue);

/**
 * Resets the integrator
 * @param pid PID controller
 */
void PID_resetIntegrator(PIDController *pid);

/**
 * Resets the derivative
 * @param pid PID controller
 */
void PID_resetDerivative(PIDController *pid);

/**
 * Resets the PID controller
 * @param pid PID controller
 */
void PID_reset(PIDController *pid);

void PID_setFeedForward(PIDController *pid, FeedForward feedForward);

#endif /* PID_H */