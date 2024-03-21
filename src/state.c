#include "state.h"
#include "IO.h"
#include "QEI.h"
#include "config.h"
#include <math.h>
#include "sensors.h"

#define ANGLE_TOLERANCE 3.0 * M_PI / 180.0
#define POS_TOLERANCE 20

static Transformation robotState;
static Direction movingDirection = NORTH;

static float estimatedAngle = 0.0;

float getEstimatedAngle()
{
    return estimatedAngle;
}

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

Direction getMovingDirection()
{
    if (robotState.theta < M_PI / 4 || robotState.theta > 7 * M_PI / 4)
    {
        return SOUTH;
    }
    else if (robotState.theta < 3 * M_PI / 4)
    {
        return EAST;
    }
    else if (robotState.theta < 5 * M_PI / 4)
    {
        return NORTH;
    }
    else 
        return WEST;
}

void state_init()
{
    robotState.x = 0.0;
    robotState.y = 0.0;
    robotState.theta = 0.0;
    movingDirection = getMovingDirection();
}

int state_predict()
{
    static long lastLeftEncoder = 0;
    static long lastRightEncoder = 0;

    long leftEncoder = QEI_getEncoderTicksLeft();
    long rightEncoder = QEI_getEncoderTicksRight();

    long deltaL = leftEncoder - lastLeftEncoder;
    long deltaR = rightEncoder - lastRightEncoder;

    lastLeftEncoder = leftEncoder;
    lastRightEncoder = rightEncoder;

    float deltaS = (deltaL + deltaR) / 2 * DELTA_TICKS_TO_DELTA_DIST;
    float deltaTheta = (float)(deltaR - deltaL) / ROTATION_TO_WHEEL_FACTOR * DELTA_TICKS_TO_DELTA_RAD / 2.0;

    if (deltaL == deltaR)
    {
        robotState.x += deltaS * cos(robotState.theta);
        robotState.y += deltaS * sin(robotState.theta);
    }
    else
    {
        float R = deltaS / deltaTheta;
        robotState.x += R * (sin(robotState.theta + deltaTheta) - sin(robotState.theta));
        robotState.y -= R * (cos(robotState.theta + deltaTheta) - cos(robotState.theta));
        robotState.theta += deltaTheta;
        robotState.theta = wrapAngle(robotState.theta);
    }

    movingDirection = getMovingDirection();

    return 0;
}
void state_get(float *x, float *y, float *theta)
{
    *x = robotState.x;
    *y = robotState.y;
    *theta = robotState.theta;
}

Direction state_getDirection()
{
    return movingDirection;
}

Vector2 state_getPosition()
{
    return (Vector2){robotState.x, robotState.y};
}

float state_getAngle()
{
    return robotState.theta;
}

Vector2 state_getSensorCenterPosition()
{
    Vector2 sensorCenter = {ROBOT_SENSOR_AXIS_OFFSET, 0};
    transformation_transform(&sensorCenter, &robotState);
    return sensorCenter;
}

void state_set(float x, float y, float theta)
{
    robotState.x = x;
    robotState.y = y;
    robotState.theta = theta;
}

int state_update()
{
    return state_predict();
}

void state_updateAngle(float angle)
{
    estimatedAngle = angle + movingDirection * M_PI / 2;

    // Check if we are relativly close to a straight angle

    float currentAngle = robotState.theta - movingDirection * M_PI / 2;

    if (SENSOR_FRONT > 100)
    {
        robotState.theta = estimatedAngle;
    }
}

void state_updateOffset(float offset)
{

    // switch (movingDirection)
    // {
    // case NORTH:
    // {
    //     float robotPos = robotState.y / MAZE_CELL_SIZE;
    //     float delta = offset - robotPos;
    //     if (delta < POS_TOLERANCE)
    //     {
    //         robotState.y -= delta;
    //     }
    //     break;
    // }
    // case EAST:
    // {
    //     float robotPos = robotState.x / MAZE_CELL_SIZE;
    //     float delta = offset - robotPos;
    //     if (delta < POS_TOLERANCE)
    //     {
    //         robotState.x += delta;
    //     }
    //     break;
    // }
    // case SOUTH:
    // {
    //     float robotPos = robotState.y / MAZE_CELL_SIZE;
    //     float delta = offset - robotPos;
    //     if (delta < POS_TOLERANCE)
    //     {
    //         robotState.y += delta;
    //     }
    //     break;
    // }
    // case WEST:
    // {
    //     float robotPos = robotState.x / MAZE_CELL_SIZE;
    //     float delta = offset - robotPos;
    //     if (delta < POS_TOLERANCE)
    //     {
    //         robotState.x -= delta;
    //     }
    //     break;
    // }
    // }
}
void state_updatePosition()
{
}
