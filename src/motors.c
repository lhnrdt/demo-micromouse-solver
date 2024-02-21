#include "xc.h"
#include "motors.h"
#include "PID.h"
#include "QEI.h"
#include "timers.h"


#if SIM_SIMULATION_MODE
#include "simulation.h"
#include "UART.h"
#define SET_MOTOR_LEFT(voltage) simulation_setMotorVoltage(SIM_MOTORLEFT_ACTUATOR_ID, voltage, &UART_TX1);
#define SET_MOTOR_RIGHT(voltage) simulation_setMotorVoltage(SIM_MOTORRIGHT_ACTUATOR_ID, voltage, &UART_TX1);
#else
#include "hBridge.h"
#define SET_MOTOR_LEFT(voltage) hBridge_setMotor1(voltage);
#define SET_MOTOR_RIGHT(voltage) hBridge_setMotor2(voltage);
#endif

PIDController motorLeftPID; // PID controller for motor 1
PIDController motorRightPID; // PID controller for motor 2

void motors_init()
{
    PID_init(&motorLeftPID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
    PID_init(&motorRightPID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
}

void motors_resetIntegralLeft()
{
    PID_resetIntegrator(&motorLeftPID);
}

void motors_resetIntegralRight()
{
    PID_resetIntegrator(&motorRightPID);
}

float RPMToVoltage(float rpm)
{
    return rpm / MOTORS_MAX_RPM * MOTORS_MAX_V;
}

void motors_stop()
{
    SET_MOTOR_LEFT(0);
    SET_MOTOR_RIGHT(0);
}

void motors_driveLeft(float desiredRPM)
{
    float currentRPM = QEI_getRPMLeft();
    unsigned long timeStamp = timers_getTimeInUS();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motorLeftPID, desiredRPM, currentRPM, timeStamp);
    SET_MOTOR_LEFT(controlVoltage);
}

void motors_driveRight(float desiredRPM)
{
    float currentRPM = QEI_getRPMRight();
    unsigned long timeStamp = timers_getTimeInUS();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motorRightPID, desiredRPM, currentRPM, timeStamp);
    SET_MOTOR_RIGHT(controlVoltage);
}
