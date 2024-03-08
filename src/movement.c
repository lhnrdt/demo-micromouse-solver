#include "movement.h"
#include "sensors.h"
#include "stdint.h"
#include "PID.h"
#include "math.h"
#include "config.h"
#include "motors.h"
#include "QEI.h"
#include "timers.h"

#define COSINE_ANGLE 0.7071067
#define SINE_ANGLE 0.7071067

PIDController angleController;
PIDController offsetController;

PIDController rotationControllerLeft;
PIDController rotationControllerRight;

/**
 * @brief Calculates the angle of the robot using the side and diagonal sensors
 * @param sideSensor The reading of the side sensor
 * @param diagonalSensor The reading of the diagonal sensor
 * @return The angle of the robot
 */
float calculateAngleError(int16_t sideSensor, int16_t diagonalSensor)
{
    // Calculate the sides of the triangle using the offsets
    float a = sideSensor + ROBOT_SENSOR_TRIANGLE_OFFSET_SIDE;
    float b = diagonalSensor + ROBOT_SENSOR_TRIANGLE_OFFSET_DIAG;

    // Calculate the opposite side of the triangle using the law of cosines
    float c = sqrt(pow(a, 2) + pow(b, 2) - 2 * a * b * COSINE_ANGLE);

    // Calculate the angle using the law of sines
    float angleError = asin(a * SINE_ANGLE / c);
    // Calculate the angle error
    angleError -= M_PI / 4;
    return angleError;
}

/**
 * @brief Calculates the offset of the robot using the side sensor and the angle
 * @param sideSensor The reading of the side sensor
 * @param angle The angle of the robot
 * @return The offset of the robot
 */
float calculateOffset(int16_t sideSensor, float angle)
{
    // Calculate the offset using the side sensor and the angle
    float offset = (sideSensor + ROBOT_SENSOR_CENTER_OFFSET_SIDE) * cos(angle);
    return offset;
}

/**
 * @brief Clamps the correction RPM to the maximum RPM
 * @param correctionRPM The correction RPM
 * @param desiredRPM The desired RPM
 * @return The clamped correction RPM
 */
float clampCorrection(float correctionRPM, float desiredRPM)
{
    // Check if the correction RPM is greater than the maximum RPM
    if (fabs(correctionRPM) + fabs(desiredRPM) > MOTORS_MAX_RPM)
    {
        // Limit the correction RPM to the maximum RPM minus the desired RPM and multiply by -1 if the desired RPM is negative
        float clampedCorrectionRPM = (MOTORS_MAX_RPM - fabs(desiredRPM)) * (-1) * (correctionRPM < 0);
        return clampedCorrectionRPM;
    }
    return correctionRPM;
}

void movement_init()
{
    PID_init(&angleController, PID_ANGLE_KP, PID_ANGLE_KI, PID_ANGLE_KD, PID_ANGLE_SMOOTHING, PID_ANGLE_MAX_OUTPUT, -PID_ANGLE_MAX_OUTPUT);
    PID_init(&offsetController, PID_OFFSET_KP, PID_OFFSET_KI, PID_OFFSET_KD, PID_OFFSET_SMOOTHING, PID_OFFSET_MAX_OUTPUT, -PID_OFFSET_MAX_OUTPUT);

    PID_init(&rotationControllerLeft, PID_ROTATION_KP, PID_ROTATION_KI, PID_ROTATION_KD, PID_ROTATION_SMOOTHING, PID_ROTATION_MAX_OUTPUT, -PID_ROTATION_MAX_OUTPUT);
    PID_init(&rotationControllerRight, PID_ROTATION_KP, PID_ROTATION_KI, PID_ROTATION_KD, PID_ROTATION_SMOOTHING, PID_ROTATION_MAX_OUTPUT, -PID_ROTATION_MAX_OUTPUT);
}

void movement_forward(float desiredSpeed)
{
    float desiredRPM = desiredSpeed;
    
    if (fabs(desiredRPM) > MOTORS_MAX_RPM)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (-1) * (desiredRPM < 0) * 0.85;
    }
    
    // Calculate the angle error using the left sensors
    float angleErrorLeft = calculateAngleError(SENSOR_LEFT, SENSOR_DIAG_LEFT);

    // Calculate the offset using the left sensors
    float offsetLeft = calculateOffset(SENSOR_LEFT, angleErrorLeft);

    // Calculate the angle error using the right sensors
    float angleErrorRight = calculateAngleError(SENSOR_RIGHT, SENSOR_DIAG_RIGHT);

    // Calculate the offset using the right sensors
    float offsetRight = calculateOffset(SENSOR_RIGHT, angleErrorRight);

    // Calculate the average angle error - a positive angle error means the robot is turning left 
    // The right angle error is negated because the right sensors are mirrored
    float angleError = (angleErrorLeft - angleErrorRight) / 2;

    // Calculate the offset from the center line - a positive offset means the robot is to the left of the center line
    float offsetError = offsetLeft - offsetRight;

    // Update the PID controllers
    unsigned long timeStamp = timers_getTimeInUS();
    float angleCorrection = PID_update(&angleController, 0, angleError, timeStamp);
    float offsetCorrection = PID_update(&offsetController, 0, offsetError, timeStamp);

    // Calculate the correction RPM - a positive correction RPM means the left motor should go faster
    float correctionRPM = angleCorrection + offsetCorrection;

    // Clamp the correction RPM, so that the maximum RPM is not exceeded
    float clampedCorrectionRPM = clampCorrection(correctionRPM, desiredRPM);

    // Drive the motors
    motors_driveLeft(desiredRPM + clampedCorrectionRPM);
    motors_driveRight(desiredRPM - clampedCorrectionRPM);
}

int movement_leftTurn()
{
    static int goalReached = 1;
    static long goalAngleLeft = 0;
    static long goalAngleRight = 0;

    if (goalReached)
    {
        goalReached = 0;
        goalAngleLeft = ENCODER_LEFT - DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT + DELTA_ANGLE_90_DEGREE_TURN;
    }

    if (ENCODER_LEFT <= goalAngleLeft && ENCODER_RIGHT >= goalAngleRight)
    {
        goalReached = 1;
        motors_stop();
    }
    else
    {
        float desiredRPMLeft = PID_update(&rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
        float desiredRPMRight = PID_update(&rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

        motors_driveLeft(desiredRPMLeft);
        motors_driveRight(desiredRPMRight);
    }

    return goalReached;

}

int movement_rightTurn()
{
    static int goalReached = 1;
    static int goalAngleLeft = 0;
    static int goalAngleRight = 0;

    if (goalReached == 1)
    {
        goalReached = 0;
        goalAngleLeft = ENCODER_LEFT + DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT - DELTA_ANGLE_90_DEGREE_TURN;
    }

    if (ENCODER_LEFT >= goalAngleLeft && ENCODER_RIGHT <= goalAngleRight)
    {
        goalReached = 1;
        motors_stop();
    }
    else
    {
        float desiredRPMLeft = PID_update(&rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
        float desiredRPMRight = PID_update(&rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

        motors_driveLeft(desiredRPMLeft);
        motors_driveRight(desiredRPMRight);
    }

    return goalReached;
}

int movement_backTurn()
{
    static int goalReached = 1;
    static long goalAngleLeft = 0;
    static long goalAngleRight = 0;

    if (goalReached == 1)
    {
        goalReached = 0;
        goalAngleLeft = ENCODER_LEFT - 2 * DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT + 2 * DELTA_ANGLE_90_DEGREE_TURN;
    }

    if (ENCODER_LEFT <= goalAngleLeft && ENCODER_RIGHT >= goalAngleRight)
    {
        goalReached = 1;
        motors_stop();
    }
    else
    {
        float desiredRPMLeft = PID_update(&rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
        float desiredRPMRight = PID_update(&rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

        motors_driveLeft(desiredRPMLeft);
        motors_driveRight(desiredRPMRight);
    }

    return goalReached;
}