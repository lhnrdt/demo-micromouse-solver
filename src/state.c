#include "state.h"
#include "config.h"
#include <math.h>   
#include "QEI.h"
#include "IO.h"

static State state;

float wrapAngle(float angle)
{
    while (angle > 2 * M_PI)
    {
        angle -= 2 * M_PI;
    }
    while (angle < 0.0)
    {
        angle += 2 * M_PI;
    }
    return angle;
}

void state_init()
{
    state.x = 0.0;
    state.y = 0.0;
    state.theta = 0.0;
}


int state_predict()
{
    static long lastLeftEncoder = 0;
    static long lastRightEncoder = 0;

    long leftEncoder = QEI_getEncoderTicksLeft();
    long rightEncoder = QEI_getEncoderTicksRight();

    long deltaL = lastLeftEncoder - leftEncoder;
    long deltaR = lastRightEncoder - rightEncoder;

    lastLeftEncoder = leftEncoder;
    lastRightEncoder = rightEncoder;
    
    float deltaS = (deltaL + deltaR) / 2 * DELTA_TICKS_TO_DELTA_DIST;
    float deltaTheta = (float)-(deltaR - deltaL) / ROBOT_WHEEL_SPACING * DELTA_TICKS_TO_DELTA_RAD * ROBOT_WHEEL_DIAMETER / 2.0;

    if (deltaL == deltaR)
    {
        state.x += deltaS * cos(state.theta);
        state.y += deltaS * sin(state.theta);
    }
    else
    {
        float R = deltaS / deltaTheta;
        state.x += R * (sin(state.theta + deltaTheta) - sin(state.theta));
        state.y -= R * (cos(state.theta + deltaTheta) - cos(state.theta));
        state.theta += deltaTheta;
        state.theta = wrapAngle(state.theta);
    }

    IO_LED2 = !IO_LED2;
    return 0;
}

void state_get(float *x, float *y, float *theta)
{
    *x = state.x;
    *y = state.y;
    *theta = state.theta;
}

void state_set(float x, float y, float theta)
{
    state.x = x;
    state.y = y;
    state.theta = theta;
}

int state_update()
{
    return state_predict();
}
