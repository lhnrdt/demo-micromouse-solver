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

Direction state_getDirection();

float getEstimatedAngle();

void state_init();

Vector2 state_getPosition();

float state_getAngle();

Vector2 state_getSensorCenterPosition();

void state_get(float *x, float *y, float *theta);

void state_set(float x, float y, float theta);

int state_predict();

int state_update();

void state_updateAngle(float angle);
void state_updateOffset(float offset);
void state_updatePosition();
#endif // STATE_H