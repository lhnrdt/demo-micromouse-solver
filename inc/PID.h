#ifndef PID_H
#define PID_H

/**
 * PID Controller struct
 */
typedef struct
{
    float Kp; // Proportional gain constant
    float Ki; // Integral gain constant
    float Kd; // Derivative gain constant
    
    float smooothing; // Smoothing factor for dError

    float errorSum; // Sum of errors

    float lastError;                      // Last error
    float lastDError;
    unsigned long lastTime;               // Last time in microseconds

    float maxIntegral; // Max integral
    float minIntegral; // Min integral

    float maxOutput; // Max output
    float minOutput; // Min output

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
void PID_init(PIDController *pid, float Kp, float Ki, float Kd, float smoothing, float maxOutput, float minOutput);

/**
 * Updates the PID controller
 * @param pid PID controller
 * @param setPoint Set point
 * @param currentValue Current value
 * @param timeStamp Time stamp in microseconds
 * @return The output
 */
float PID_update(PIDController *pid, float setPoint, float currentValue, unsigned long timeStamp);

/**
 * Resets the integrator
 * @param pid PID controller
 */
void PID_resetIntegrator(PIDController *pid);

#endif /* PID_H */