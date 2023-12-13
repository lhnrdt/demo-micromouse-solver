/* 
 * File:   movement.h
 * Description: 
 *
 * Created on December 6, 2023, 1:49 PM
 */

#ifndef MOVEMENT_H
#define	MOVEMENT_H

#include "sensors.h"
#include "motorControls.h"

/**
 * Moves Robot Forward
 * @param speed in m/s
 */
void moveForward(float speed);

/**
 * Moves Robot Backwards
 * @param speed in m/s
 */
void moveBackward(float speed);

/**
 * Performs a 90 degree left turn
 */
void turnLeft();

/**
 * Performs a 90 degree right turn
 */
void turnRight();

/**
 * Performs a 180 degree turn
 */
void turn180();


#endif	/* MOVEMENT_H */

