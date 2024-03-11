/*
 * File:   movement.h
 * Description:
 *
 * Created on December 6, 2023, 1:49 PM
 */

#ifndef MOVEMENT_H
#define MOVEMENT_H

#include <stdbool.h>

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
bool movement_TurnClockwise(float angle);


/**
 * Moves the robot forward until it detects the i-th spacing on the left or right side
 * @param desiredRPM the desired speed in rpm
 * @param left true if the robot should move forward until the i-th spacing on the left side
 * @param spacings the i-th spacing
*/
bool movement_forwardUntilSpacing(float desiredRPM, bool left, int spacings);

#endif /* MOVEMENT_H */
