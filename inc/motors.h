/*
 * File:   motors.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORS_H
#define MOTORS_H
#include <xc.h>

#define MOTOR1_BITS_OF_RESOLUTION 10
#define MOTOR1_MAX_V 6

void motors_simSetVoltage(uint8_t actuatorId, float voltage, void (*txFunction)(uint8_t));

#endif /* MOTORS_H */
