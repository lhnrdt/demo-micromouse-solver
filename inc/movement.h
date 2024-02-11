/*
 * File:   movement.h
 * Description:
 *
 * Created on December 6, 2023, 1:49 PM
 */

#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "motors.h"
#include "sensors.h"

/**
 * Moves Robot Forward
 * @param speed in m/s
 * TODO: implement
 */
void movement_forward(float speed);

/**
 * Moves Robot Backwards
 * @param speed in m/s
 * TODO: implement
 */
void movement_backward(float speed);

/**
 * Performs a 90 degree left turn
 * TODO: implement
 */
void movement_left();

/**
 * Performs a 90 degree right turn
 * TODO: implement
 */
void movement_right();

/**
 * Performs a 180 degree turn
 * TODO: implement
 */
void movement_180();

#endif /* MOVEMENT_H */
