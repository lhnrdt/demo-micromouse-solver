/*
 * File:   motors.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORS_H
#define MOTORS_H

/**
 * @brief Initializes the motors.
 */
void motors_initLeft();
void motors_initRight();

/**
 * @brief Resets the integral term for the left motor.
 */
void motors_resetIntegralLeft();

/**
 * @brief Resets the integral term for the right motor.
 */
void motors_resetIntegralRight();

/**
 * @brief Stops the motors.
 */
void motors_stop();

/**
 * @brief Drives the left motor.
 *
 * This function drives left motor to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotorLeft(float desiredRPM);

/**
 * @brief Drives the right motor.
 *
 * This function drives right motor to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveMotorRight(float desiredRPM);

#endif /* MOTORS_H */
