/*
 * File:   motors.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORS_H
#define MOTORS_H
#include "PID.h"

#if SIM_SIMULATION_MODE
#include "UART.h"
#include "simulation.h"
#define SET_MOTOR_LEFT(voltage) simulation_setMotorVoltage(SIM_MOTORLEFT_ACTUATOR_ID, voltage, &UART_TX1);
#define SET_MOTOR_RIGHT(voltage) simulation_setMotorVoltage(SIM_MOTORRIGHT_ACTUATOR_ID, voltage, &UART_TX1);
#else
#include "hBridge.h"
#define SET_MOTOR_LEFT(voltage) hBridge_setMotor1(voltage);
#define SET_MOTOR_RIGHT(voltage) hBridge_setMotor2(voltage);
#define BRAKE_MOTOR_LEFT() hBridge_brakeMotor1();
#define BRAKE_MOTOR_RIGHT() hBridge_brakeMotor2();
#endif

extern PIDController motorLeftPID;  // PID controller for motor 1
extern PIDController motorRightPID; // PID controller for motor 2

/**
 * @brief Initializes the motors.
 */
void motors_init();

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
void motors_driveLeft(float desiredRPM);

/**
 * @brief Drives the right motor.
 *
 * This function drives right motor to the desired RPM. It uses a feed forward control strategy together with a PID controller.
 *
 * @param desiredRPM The desired RPM.
 */
void motors_driveRight(float desiredRPM);

#endif /* MOTORS_H */
