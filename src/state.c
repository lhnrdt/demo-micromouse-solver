#include "state.h"
#include "config.h"
#include <math.h>   
#include "QEI.h"
#include "IO.h"

static Transformation robotState;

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
    robotState.x = 0.0;
    robotState.y = 0.0;
    robotState.theta = 0.0;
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
    float deltaTheta = (float)(deltaR - deltaL) / ROBOT_WHEEL_SPACING * DELTA_TICKS_TO_DELTA_RAD * ROBOT_WHEEL_DIAMETER / 2.0;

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

    return 0;
}
void state_get(float* x, float* y, float* theta){
    *x = robotState.x;
    *y = robotState.y;
    *theta = robotState.theta;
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

void state_updateAngle(float angle){
    
}
void state_updateOffset(float offset){
    
}
void state_updatePosition(){
    
}
