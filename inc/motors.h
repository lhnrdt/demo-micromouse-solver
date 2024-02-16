/*
 * File:   motors.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORS_H
#define MOTORS_H
#include <xc.h>

#define MOTORS_GEAR_RATIO 33

#define MOTORS_BITS_OF_RESOLUTION 10

#define MOTORS_MAX_V 6
#define MOTORS_MAX_RPM 1 // Max RPM of Motor

#define MOTORS_PID_KP 0.5
#define MOTORS_PID_KI 0.0
#define MOTORS_PID_KD 0.0

void motors_resetIntegral1();
void motors_resetIntegral2();

void motors_driveMotor1(float desiredRPM);
void motors_driveMotor2(float desiredRPM);

#endif /* MOTORS_H */
