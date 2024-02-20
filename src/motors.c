#include "motors.h"
#include "PID.h"
#include "QEI.h"
#include "timers.h"

#if SIM_SIMULATION_MODE
#define SET_MOTOR_LEFT(voltage) simulation_setMotorVoltage(SIM_MOTORLEFT_ACTUATOR_ID, voltage, &UART_TX1);
#define SET_MOTOR_RIGHT(voltage) simulation_setMotorVoltage(SIM_MOTORRIGHT_ACTUATOR_ID, voltage, &UART_TX1);
#else
#include "hBridge.h"
#define SET_MOTOR_LEFT(voltage) hBridge_setMotor1(voltage);
#define SET_MOTOR_RIGHT(voltage) hBridge_setMotor2(voltage);
#endif

PIDController motor1PID; // PID controller for motor 1
PIDController motor2PID; // PID controller for motor 2

// Initialize the PID controllers
void motors_initLeft()
{
    PID_init(&motor1PID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
}

void motors_initRight()
{
    PID_init(&motor2PID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
}

/**
 * @brief Resets the integral term for the left motor.
 */
void motors_resetIntegralLeft()
{
    PID_resetIntegrator(&motor1PID);
}

/**
 * @brief Resets the integral term for the right motor.
 */
void motors_resetIntegralRight()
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
 * @brief Drives the left motor.
 *
 * This function drives the left motor to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotorLeft(float desiredRPM)
{
    float currentRPM = QEI_getRPMMotor1();
    unsigned long timeStamp = timers_getTimeInUS();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motor1PID, desiredRPM, currentRPM, timeStamp);
    SET_MOTOR_LEFT(controlVoltage);
}

/**
 * @brief Drives the right motor.
 *
 * This function drives the right motor to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotorRight(float desiredRPM)
{
    float currentRPM = QEI_getRPMMotor2();
    unsigned long timeStamp = timers_getTimeInUS();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motor2PID, desiredRPM, currentRPM, timeStamp);
    SET_MOTOR_RIGHT(controlVoltage);
}
