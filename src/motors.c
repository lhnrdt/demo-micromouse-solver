#include "motors.h"
#include "PID.h"
#include "QEI.h"
#include "hBridge.h"
#include "timers.h"

PIDController motor1PID; // PID controller for motor 1
PIDController motor2PID; // PID controller for motor 2

// Initialize the PID controllers
void motors_init1()
{
    PID_init(&motor1PID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
}

void motors_init2()
{
    PID_init(&motor2PID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
}

/**
 * @brief Resets the integral term for motor 1.
 */
void motors_resetIntegral1()
{
    PID_resetIntegrator(&motor1PID);
}

/**
 * @brief Resets the integral term for motor 2.
 */
void motors_resetIntegral2()
{
    PID_resetIntegrator(&motor2PID);
}

/**
 * @brief Converts RPM to voltage.
 *
 * This function converts the desired RPM to a voltage value for the feed forward control.
 *
 * @param rpm The desired RPM.
 * @return The voltage value.
 */
float RPMToVoltage(float rpm)
{
    return rpm / MOTORS_MAX_RPM * MOTORS_MAX_V;
}

/**
 * @brief Drives motor 1.
 *
 * This function drives motor 1 to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotor1(float desiredRPM)
{
    float currentRPM = QEI_getRPMMotor1();
    unsigned long timeStamp = timers_getTimeInMicroseconds();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motor1PID, desiredRPM, currentRPM, timeStamp);
    hbridge_setMotor1(controlVoltage);
}

/**
 * @brief Drives motor 2.
 *
 * This function drives motor 2 to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotor2(float desiredRPM)
{
    float currentRPM = QEI_getRPMMotor2();
    unsigned long timeStamp = timers_getTimeInMicroseconds();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motor2PID, desiredRPM, currentRPM, timeStamp);
    hbridge_setMotor2(controlVoltage);
}
