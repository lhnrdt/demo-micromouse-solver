#include "xc.h"
#include "motors.h"
#include "PID.h"
#include "QEI.h"
#include "timers.h"
#include "UART.h"
#include "sensors.h"


PIDController motorLeftPID; // PID controller for motor 1
PIDController motorRightPID; // PID controller for motor 2

void motors_init()
{
    PID_init(&motorLeftPID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_PID_SMOOTHING, MOTORS_MAX_V, -MOTORS_MAX_V);
    PID_init(&motorRightPID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_PID_SMOOTHING, MOTORS_MAX_V, -MOTORS_MAX_V);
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
}

void motors_driveLeft(float desiredRPM)
{
    float currentRPM = QEI_getRPMLeft();
    unsigned long timeStamp = timers_getTimeInUS();
    float controlVoltage = desiredRPM * MOTORS_RPM_TO_VOLTAGE_CONSTANT_LEFT + PID_update(&motorLeftPID, desiredRPM, currentRPM, timeStamp);
    SET_MOTOR_LEFT(controlVoltage);
}

void motors_driveRight(float desiredRPM)
{
    float currentRPM = QEI_getRPMRight();
    unsigned long timeStamp = timers_getTimeInUS();
    float controlVoltage = desiredRPM * MOTORS_RPM_TO_VOLTAGE_CONSTANT_RIGHT + PID_update(&motorRightPID, desiredRPM, currentRPM, timeStamp);
    SET_MOTOR_RIGHT(controlVoltage);
}
