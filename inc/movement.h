/*
 * File:   movement.h
 * Description:
 *
 * Created on December 6, 2023, 1:49 PM
 */

#ifndef MOVEMENT_H
#define MOVEMENT_H
#include "PID.h"

#include <stdint.h>
#include <stdbool.h>

extern PIDController angleController;
extern PIDController offsetController;

extern PIDController rotationControllerLeft;
extern PIDController rotationControllerRight;

extern uint8_t leftSensor;
extern uint8_t diagonalLeftSensor;
extern uint8_t frontSensor;
extern uint8_t diagonalRightSensor;
extern uint8_t rightSensor;

/**
 * Initializes the movement module
 */
void movement_init();

/**
 * Sets the desired speed in rpm
 * @param desiredRPM the desired speed in rpm
 */
void movement_setRPM(float desiredRPM);

/**
 * Moves the robot forward with a given rpm
 */
void movement_forwardControl(float desiredRPM);

/**
 * Turns the robot clockwise by a given angle
 * @param angle in degrees
 */
int movement_TurnClockwise(int angle);

/**
 * Moves the robot forward until it detects the i-th spacing on the left or right side
 * @param spacings the i-th spacing - positive for right, negative for left, 0 for front
 */
int movement_forwardUntilSpacing(int spacings);

/**
 * Moves the robot forward for a given distance#
 * @param distance the distance in mm
 */
int movement_forwardUntilDistance(int distance);

/**
 * Waits for a given amount of time
 * @param time in milliseconds
 */
int movement_waitInMS(int timeInMs);

#endif /* MOVEMENT_H */
