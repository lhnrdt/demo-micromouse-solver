#ifndef STATE_H
#define STATE_H

#include "transformation.h"

typedef enum
{
    SOUTH,
    EAST,
    NORTH,
    WEST
} Direction;

/**
 * @brief Get the current moving direction of the mouse
 */
Direction state_getDirection();

/**
 * @brief Get the estimated angle of the mouse
 */
float state_getEstimatedAngle();

/**
 * @brief initialize the state of the mouse
 */
void state_init();

/**
 * @brief Get the position of the mouse
 */
Vector2 state_getPosition();

/**
 * @brief Get the angle of the mouse
 */
float state_getAngle();

/**
 * @brief Get the center position of the sensors
 */
Vector2 state_getSensorCenterPosition();

/**
 * @brief Read the current state of the mouse
 */
void state_get(float *x, float *y, float *theta);

/**
 * @brief Set the state of the mouse
 */
void state_set(float x, float y, float theta);

/**
 * @brief Predict the position of the mouse from current encoder values
 */
int state_predict();

/**
 * @brief Update the state of the mouse
 */
int state_update();

/**
 * @brief Update the angle based on the current direction and a wall
 */
void state_resetAngleError(float angle);

/**
 * @brief Update the offset of the mouse based on the current direction and a wall
 */
void state_resetLateralOdometryError(float offset);

void state_snapToClosestCellCenter();

/***
 * @brief UNIMPLEMENTED
 */
void state_updatePosition();
#endif // STATE_H