/*
 * File:   hBdrige.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef HBRIGDE_H
#define HBRIGDE_H
#include "config/config.h"
#include <xc.h>



extern float hBridge_motor1Voltage;
extern float hBridge_motor2Voltage;

/**
 * @brief Sets up the h-bridge for controlling the motor.
 *
 * This function initializes the necessary pins and registers
 * to configure the h-bridge for motor control.
 */
void hBridge_setup();

/**
 * @brief Brakes motor 1.
 *
 * This function applies a brake to motor 1, effectively stopping it.
 */
void hBridge_brakeMotor1();

/**
 * @brief Brakes motor 2.
 *
 * This function applies a brake to motor 2, effectively stopping it.
 */
void hBridge_brakeMotor2();

/**
 * @brief Sets the voltage for motor 1.
 *
 * This function sets the voltage for motor 1 and sets the PWM duty cycle
 *
 * @param voltage The voltage for motor 1.
 */
void hBridge_setMotor1(float voltage);

/**
 * @brief Sets the voltage for motor 2.
 *
 * This function sets the voltage for motor 2 and sets the PWM duty cycle
 *
 * @param voltage The voltage for motor 2.
 */
void hBridge_setMotor2(float voltage);

#endif /* HBRIGDE_H */