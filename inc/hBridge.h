/*
 * File:   hBdrige.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef HBRIGDE_H
#define HBRIGDE_H
#include "config.h"
#include <xc.h>

/**
 * @brief Sets up the h-bridge for controlling the motor.
 *
 * This function initializes the necessary pins and registers
 * to configure the h-bridge for motor control.
 */
void hbridge_setup();

/**
 * @brief Puts the h-bridge in standby mode.
 *
 * This function puts the h-bridge in standby mode, effectively
 * disabling the motors.
 */
void hbridge_standby();

/**
 * @brief Sets the voltage for motor 1.
 *
 * This function sets the voltage for motor 1 and sets the PWM duty cycle
 *
 * @param voltage The voltage for motor 1.
 */
void hbridge_setMotor1(float voltage);

/**
 * @brief Sets the voltage for motor 2.
 *
 * This function sets the voltage for motor 2 and sets the PWM duty cycle
 *
 * @param voltage The voltage for motor 2.
 */
void hbridge_setMotor2(float voltage);

#endif /* HBRIGDE_H */