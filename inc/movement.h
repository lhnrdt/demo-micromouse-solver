/*
 * File:   movement.h
 * Description:
 *
 * Created on December 6, 2023, 1:49 PM
 */

#ifndef MOVEMENT_H
#define MOVEMENT_H
#include "PID.h"

extern PIDController angleController;
extern PIDController offsetController;

extern PIDController rotationControllerLeft;
extern PIDController rotationControllerRight;

/**
 * Initializes the movement module
 */
void movement_init();

/**
 * Moves the robot forward with a given rpm 
 * @param desiredRPM the desired speed in rpm
 */
void movement_forward(float desiredRPM);

/**
 * Turns the robot clockwise by a given angle
 * @param angle in degrees
 */
int movement_TurnClockwise(float angle);


/**
 * Moves the robot forward until it detects the i-th spacing on the left or right side
 * @param desiredRPM the desired speed in rpm
 * @param mode 0: Front Sensot, 1: Left Sensor, 2: Right Sensor
 * @param spacings the i-th spacing
*/
int movement_forwardUntilSpacing(float desiredRPM, int mode, int spacings);

/**
 * Waits for a given amount of time
 * @param time in milliseconds
 */
int movement_waitInMS(float timeInMs);

#endif /* MOVEMENT_H */
