#include "state.h"
#include "IO.h"
#include "QEI.h"
#include "UART.h"
#include "config/config.h"
#include "sensors.h"

#include <math.h>
#include <stdlib.h>

#define MAX_ODOMETRY_CORRECTION 80
#define ANGLE_TOLERANCE 3.0 * M_PI / 180.0

static Transformation robotState;
static Direction movingDirection = MAZE_START_DIR;

static float estimatedAngle = 0.0;

float state_getEstimatedAngle()
{
    return estimatedAngle;
}

/**
 * @brief wraps the angle to if greater than two pi
 * @private
 */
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

/**
 * @brief returns the current orientation, according to calculated theta angle
 * @private
 */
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
    robotState.x = MAZE_START_X * MAZE_CELL_SIZE;
    robotState.y = MAZE_START_Y * MAZE_CELL_SIZE;
    robotState.theta = MAZE_START_DIR * M_PI / 2;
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

void state_resetAngleError(float angle)
{

    if (SENSOR_FRONT == SENSORS_MAX)
    {
        estimatedAngle = angle + movingDirection * M_PI / 2;
        robotState.theta = estimatedAngle;
    }
}

int calculateOdometryOffset(int pos)
{
    int lowerBound = (pos / (int)MAZE_CELL_SIZE) * (int)MAZE_CELL_SIZE;
    int upperBound = lowerBound + (int)MAZE_CELL_SIZE;
    // Calculate offset based on proximity to lower or upper bound
    if (abs(pos - lowerBound) < abs(upperBound - pos))
    {
        return pos - lowerBound; // Closer to lower bound
    }
    else
    {
        return pos - upperBound; // Closer to upper bound or equally close to both
    }
}

void state_resetLateralOdometryError(float offset)
{
    if (SENSOR_FRONT != SENSORS_MAX_GOOD_READING_MM) return;

    switch (movingDirection)
    {
    case NORTH:
    {
        // calculate the offset to the closest cell center according to the estimated odometry position
        float robotPos = calculateOdometryOffset((int)robotState.y);

        // calculate the difference to the measured offset by the sensors
        float delta = offset - robotPos;
        if (delta < MAX_ODOMETRY_CORRECTION)
        {
            robotState.y -= delta; // correct the offset, if larger than threshold
        }
        break;
    }
    case EAST:
    {

        float robotPos = calculateOdometryOffset((int)robotState.x);
        float delta = offset - robotPos;
        if (delta < MAX_ODOMETRY_CORRECTION)
        {
            robotState.x += delta;
        }
        break;
    }
    case SOUTH:
    {
        float robotPos = calculateOdometryOffset((int)robotState.y);
        float delta = offset - robotPos;
        if (delta < MAX_ODOMETRY_CORRECTION)
        {
            robotState.y += delta;
        }
        break;
    }
    case WEST:
    {
        float robotPos = calculateOdometryOffset((int)robotState.x);
        float delta = offset - robotPos;
        if (delta < MAX_ODOMETRY_CORRECTION)
        {
            robotState.x -= delta;
        }
        break;
    }
    }
}

void state_snapToClosestCellCenter()
{
    float deltaX = calculateOdometryOffset((int)robotState.x);
    float deltaY = calculateOdometryOffset((int)robotState.y);
    if (abs(deltaX) < MAX_ODOMETRY_CORRECTION) robotState.x -= deltaX;
    if (abs(deltaY) < MAX_ODOMETRY_CORRECTION) robotState.y -= deltaY;
}

/**
 * TODO: implement
 */
void state_updatePosition()
{
}
