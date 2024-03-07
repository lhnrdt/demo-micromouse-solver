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
 * Moves Robot Forward
 * @param speed in m/s
 */
void movement_forward(float speed);

/**
 * Performs a 90 degree left turn
 */
bool movement_leftTurn();

/**
 * Performs a 90 degree right turn
 */
bool movement_rightTurn();

/**
 * Performs a 180 degree turn
 */
bool movement_backTurn();

#endif /* MOVEMENT_H */
