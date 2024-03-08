#include "movement.h"
#include "sensors.h"
#include "stdint.h"
#include "PID.h"
#include "math.h"
#include "config.h"
#include "motors.h"
#include "QEI.h"
#include "timers.h"
#include "UART.h"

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
        // Limit the correction RPM to the maximum RPM minus the desired RPM and multiply by -1 if the desired RPM is negative else by 1
        float clampedCorrectionRPM = (MOTORS_MAX_RPM - fabs(desiredRPM)) * (correctionRPM < 0 ? -1 : 1);
        return clampedCorrectionRPM;
    }
    return correctionRPM;
}

void movement_init()
{
    PID_init(&angleController, MOVEMENT_PID_ANGLE_KP, MOVEMENT_PID_ANGLE_KI, MOVEMENT_PID_ANGLE_KD, MOVEMENT_PID_ANGLE_SMOOTHING, MOVEMENT_PID_ANGLE_MAX_OUTPUT, -MOVEMENT_PID_ANGLE_MAX_OUTPUT);
    PID_init(&offsetController, MOVEMENT_PID_OFFSET_KP, MOVEMENT_PID_OFFSET_KI, MOVEMENT_PID_OFFSET_KD, MOVEMENT_PID_OFFSET_SMOOTHING, MOVEMENT_PID_OFFSET_MAX_OUTPUT, -MOVEMENT_PID_OFFSET_MAX_OUTPUT);

    PID_init(&rotationControllerLeft, MOVEMENT_PID_ROTATION_KP, MOVEMENT_PID_ROTATION_KI, MOVEMENT_PID_ROTATION_KD, MOVEMENT_PID_ROTATION_SMOOTHING, MOVEMENT_PID_ROTATION_MAX_OUTPUT, -MOVEMENT_PID_ROTATION_MAX_OUTPUT);
    PID_init(&rotationControllerRight, MOVEMENT_PID_ROTATION_KP, MOVEMENT_PID_ROTATION_KI, MOVEMENT_PID_ROTATION_KD, MOVEMENT_PID_ROTATION_SMOOTHING, MOVEMENT_PID_ROTATION_MAX_OUTPUT, -MOVEMENT_PID_ROTATION_MAX_OUTPUT);
}

void movement_forward(float desiredSpeed)
{
    float desiredRPM = desiredSpeed;
    
    if (fabs(desiredRPM) > MOTORS_MAX_RPM * MOVEMENT_FORWARD_MAX_RPM_FACTOR)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (desiredRPM < 0 ? -1 : 1) * MOVEMENT_FORWARD_MAX_RPM_FACTOR;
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

    float desiredRPMLeft = desiredRPM + clampedCorrectionRPM;
    float desiredRPMRight = desiredRPM - clampedCorrectionRPM;

    // Drive the motors
    motors_driveLeft(desiredRPMLeft);
    motors_driveRight(desiredRPMRight);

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

    if (fabs(ENCODER_LEFT - goalAngleLeft) < MOVEMENT_ROTATION_TOLERANCE && fabs(ENCODER_RIGHT - goalAngleRight) < MOVEMENT_ROTATION_TOLERANCE)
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
    static long goalAngleLeft = 0;
    static long goalAngleRight = 0;

    if (goalReached == 1)
    {
        goalReached = 0;
        goalAngleLeft = ENCODER_LEFT + DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT - DELTA_ANGLE_90_DEGREE_TURN;
    }
    
    if (fabs(ENCODER_LEFT - goalAngleLeft) < MOVEMENT_ROTATION_TOLERANCE && fabs(ENCODER_RIGHT - goalAngleRight) < MOVEMENT_ROTATION_TOLERANCE)
    {
        goalReached = 1;
        motors_stop();
    }

    float desiredRPMLeft = PID_update(&rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
    float desiredRPMRight = PID_update(&rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

    motors_driveLeft(desiredRPMLeft);
    motors_driveRight(desiredRPMRight);
    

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

    if (fabs(ENCODER_LEFT - goalAngleLeft) < MOVEMENT_ROTATION_TOLERANCE && fabs(ENCODER_RIGHT - goalAngleRight) < MOVEMENT_ROTATION_TOLERANCE)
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