/*
 * File:   movement.h
 * Description:
 *
 * Created on December 6, 2023, 1:49 PM
 */

#ifndef MOVEMENT_H
#define MOVEMENT_H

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
int movement_TurnClockwise(int angle);

#endif /* MOVEMENT_H */
