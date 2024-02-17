/*
 * File:   motors.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORS_H
#define MOTORS_H
#include "config.h"
#include <xc.h>

/**
 * @brief Initializes the motors.
 */
void motors_init1();
void motors_init2();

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
