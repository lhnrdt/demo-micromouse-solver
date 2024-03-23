#include "motors.h"
#include "PID.h"
#include "QEI.h"
#include "UART.h"
#include "sensors.h"
#include "timers.h"
#include "xc.h"

PIDController motorLeftPID;  // PID controller for motor 1
PIDController motorRightPID; // PID controller for motor 2

float motorFeedForwardLeft(float setPoint, float currentValue)
{
    return setPoint * MOTORS_RPM_TO_VOLTAGE_CONSTANT_LEFT;
}

float motorFeedForwardRight(float setPoint, float currentValue)
{
    return setPoint * MOTORS_RPM_TO_VOLTAGE_CONSTANT_RIGHT;
}

void motors_init()
{
    PID_init(&motorLeftPID, MOTORS_PID_LEFT_ID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_PID_SMOOTHING, MOTORS_PID_MAX_ACC, MOTORS_MAX_V, -MOTORS_MAX_V);
    PID_init(&motorRightPID, MOTORS_PID_RIGHT_ID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_PID_SMOOTHING, MOTORS_PID_MAX_ACC, MOTORS_MAX_V, -MOTORS_MAX_V);

    PID_setFeedForward(&motorLeftPID, &motorFeedForwardLeft);
    PID_setFeedForward(&motorRightPID, &motorFeedForwardRight);
}

void motors_resetIntegralLeft()
{
    PID_resetIntegrator(&motorLeftPID);
}

void motors_resetIntegralRight()
{
    PID_resetIntegrator(&motorRightPID);
}

void motors_stop()
{
    BRAKE_MOTOR_LEFT();
    BRAKE_MOTOR_RIGHT();
    PID_reset(&motorLeftPID);
    PID_reset(&motorRightPID);
}

void motors_driveLeft(float desiredRPM)
{
    float currentRPM = QEI_getRPMLeft();
    float controlVoltage = PID_update(&motorLeftPID, desiredRPM, currentRPM);
    SET_MOTOR_LEFT(controlVoltage);
}

void motors_driveRight(float desiredRPM)
{
    float currentRPM = QEI_getRPMRight();
    float controlVoltage = PID_update(&motorRightPID, desiredRPM, currentRPM);
    SET_MOTOR_RIGHT(controlVoltage);
}
