#include "motors.h"
#include "PID.h"
#include "QEI.h"
#include "hBridge.h"
#include "timers.h"

// Need absolute value
#include <stdlib.h>

PIDController motor1PID;
PIDController motor2PID;

PID_setup(&motor1PID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);
PID_setup(&motor2PID, MOTORS_PID_KP, MOTORS_PID_KI, MOTORS_PID_KD, MOTORS_MAX_V, -MOTORS_MAX_V);

void motors_resetIntegral1() {
    PID_resetIntegrator(&motor1PID);
}

void motors_resetIntegral2() {
    PID_resetIntegrator(&motor2PID);
}

float RPMToVoltage(float rpm) {
    return rpm / MOTORS_MAX_RPM * MOTORS_MAX_V;
}

void motors_driveMotor1(float desiredRPM) {
    float currentRPM =  QEI_getRPMMotor1();
    long timeStamp = timers_getTimeInMicroseconds();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motor1PID, desiredRPM, currentRPM, timeStamp);
    hBridge_setPWM1(controlVoltage);
}

void motors_driveMotor2(float desiredRPM) { 
    float currentRPM =  QEI_getRPMMotor2();
    long timeStamp = timers_getTimeInMicroseconds();
    float controlVoltage = RPMToVoltage(desiredRPM) + PID_update(&motor2PID, desiredRPM, currentRPM, timeStamp);
    hBridge_setPWM2(controlVoltage);
}
