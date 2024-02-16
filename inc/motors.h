/*
 * File:   motors.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORS_H
#define MOTORS_H
#include <xc.h>

#define MOTORS_GEAR_RATIO 33            // Gear ratio of the motor

#define MOTORS_BITS_OF_RESOLUTION 10    // Bits of resolution of the encoder

#define MOTORS_MAX_V 6                  // Max voltage of Motor
#define MOTORS_MAX_RPM 1                // Max RPM of Motor

#define MOTORS_PID_KP 0.5               // PID controller Gain constant
#define MOTORS_PID_KI 0.0               // PID controller Integral constant
#define MOTORS_PID_KD 0.0               // PID controller Derivative constant

/**
 * @brief Resets the integral term for motor 1.
 */
void motors_resetIntegral1();

/**
 * @brief Resets the integral term for motor 2.
 */
void motors_resetIntegral2();

/**
 * @brief Drives motor 1.
 * 
 * This function drives motor 1 to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 * 
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotor1(float desiredRPM);

/**
 * @brief Drives motor 2.
 * 
 * This function drives motor 2 to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 * 
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotor2(float desiredRPM);

#endif /* MOTORS_H */
