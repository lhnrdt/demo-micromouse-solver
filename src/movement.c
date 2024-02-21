#include "movement.h"
#include "sensors.h"
#include "stdint.h"
#include "PID.h"
#include "movingAverage.h"
#include "math.h"
#include "config.h"
#include "motors.h"
#include "QEI.h"

float COSINE_ANGLE = cos(ROBOT_SENSOR_TRIANGLE_ANGLE); // Cosine of Angle between the side sensors and the diagonal sensors
float SINE_ANLGE = sin(ROBOT_SENSOR_TRIANGLE_ANGLE); // Sine of Angle between the side sensors and the diagonal sensors
float SPEED_TO_RPM_FACTOR = 60 * 1000 / (M_PI * ROBOT_WHEEL_DIAMETER); // Conversion factor from speed in meter per second to RPM

float DELTA_ANGLE_90_DEGREE_TURN = ((ROBOT_WHEEL_SPACING * M_PI / 4) / ROBOT_WHEEL_DIAMETER) * 360; // Wheel turn angle required for a 90 degree turn (in degrees)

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
float calculateAngle(int16_t sideSensor, int16_t diagonalSensor)
{
    // Calculate the sides of the triangle using the offsets
    float a = sideSensor + ROBOT_SENSOR_TRIANGLE_OFFSET_SIDE;
    float b = diagonalSensor + ROBOT_SENSOR_TRIANGLE_OFFSET_DIAG;
    
    // Calculate the opposite side of the triangle using the law of cosines
    float c = sqrt(pow(a, 2) + pow(b, 2) - 2 * a * b * COSINE_ANGLE);

    // Calculate the angle using the law of sines
    float angle = asin(a * SINE_ANLGE / c);
    // Calculate the angle error
    angle -= M_PI / 4;
    return angle;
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
    angleController = PID_init(AngleController, 0.1, 0.0, 0.1, 0.1, 0.1);
    offsetController = PID_init(OffsetController, 0.1, 0.0, 0.1, 0.1, 0.1);

    rotationControllerLeft = PID_init(RotationController, 0.1, 0.0, 0.1, 0.1, 0.1);
    rotationControllerRight = PID_init(RotationController, 0.1, 0.0, 0.1, 0.1, 0.1);
}

void movement_forward(float desiredSpeed)
{
    float desiredRPM = desiredSpeed * SPEED_TO_RPM_FACTOR;
    if (fabs(desiredRPM) > MOTORS_MAX_RPM)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (-1) * (desiredRPM < 0) * 0.85;
    }
    
    // Calculate the angle error unsing the left sensors
    float angleErrorLeft = calculateAngle(SENSOR_LEFT, SENSOR_DIAG_LEFT);

    // Calculate the offset using the left sensors
    float offsetLeft = calculateOffset(SENSOR_LEFT, angleErrorLeft);

    // Calculate the angle error unsing the right sensors
    float angleErrorRight = calculateAngle(SENSOR_RIGHT, SENSOR_DIAG_RIGHT);

    // Calculate the offset using the right sensors
    float offsetRight = calculateOffset(SENSOR_RIGHT, angleErrorRight);

    // Calculate the average angle error - a positive angle error means the robot is turning left 
    // The right angle error is negated because the right sensors are mirrored
    float angleError = (angleErrorLeft - angleErrorRight) / 2;

    // Calculate the offset from the center line - a positive offset means the robot is to the left of the center line
    float offsetError = offsetRight - offsetLeft;

    // Update the PID controllers
    unsigned long timeStamp = timers_getTimeInUS();
    float angleCorrection = PID_update(angleController, 0, angleError, timeStamp);
    float offsetCorrection = PID_update(offsetController, 0, offsetError, timeStamp);

    // Calculate the correction RPM - a positive correction RPM means the left motor should go faster
    float correctionRPM = angleCorrection + offsetCorrection;

    // Clamp the correction RPM, so that the maximum RPM is not exceeded
    float clampedCorrectionRPM = clampCorrection(correctionRPM, desiredRPM);

    // Drive the motors
    motors_driveMotorLeft(desiredRPM + clampedCorrectionRPM);
    motors_driveMotorRight(desiredRPM - clampedCorrectionRPM);
}

bool movement_leftTurn()
{
    static bool goalReached = true;
    static long goalAngleLeft = 0;
    static long goalAngleRight = 0;

    if (goalReached)
    {
        goalReached = false;
        goalAngleLeft = ENCODER_LEFT - DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT + DELTA_ANGLE_90_DEGREE_TURN;
    }

    if (ENCODER_LEFT <= goalAngleLeft && ENCODER_RIGHT >= goalAngleRight)
    {
        goalReached = true;
        motors_stop();
    }
    else
    {
        float desiredRPMLeft = PID_update(rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
        float desiredRPMRight = PID_update(rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

        motors_driveMotorLeft(desiredRPMLeft);
        motors_driveMotorRight(desiredRPMRight);
    }

    return goalReached;

}

/**
 * Performs a 90 degree right turn
 * TODO: implement
 */
bool movement_rightTurn()
{
    static bool goalReached = true;
    static long goalAngleLeft = 0;
    static long goalAngleRight = 0;

    if (goalReached)
    {
        goalReached = false;
        goalAngleLeft = ENCODER_LEFT + DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT - DELTA_ANGLE_90_DEGREE_TURN;
    }

    if (ENCODER_LEFT >= goalAngleLeft && ENCODER_RIGHT <= goalAngleRight)
    {
        goalReached = true;
        motors_stop();
    }
    else
    {
        float desiredRPMLeft = PID_update(rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
        float desiredRPMRight = PID_update(rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

        motors_driveMotorLeft(desiredRPMLeft);
        motors_driveMotorRight(desiredRPMRight);
    }

    return goalReached;
}

bool movement_backTurn()
{
    static bool goalReached = true;
    static long goalAngleLeft = 0;
    static long goalAngleRight = 0;

    if (goalReached)
    {
        goalReached = false;
        goalAngleLeft = ENCODER_LEFT - 2 * DELTA_ANGLE_90_DEGREE_TURN;
        goalAngleRight = ENCODER_RIGHT + 2 * DELTA_ANGLE_90_DEGREE_TURN;
    }

    if (ENCODER_LEFT <= goalAngleLeft && ENCODER_RIGHT >= goalAngleRight)
    {
        goalReached = true;
        motors_stop();
    }
    else
    {
        float desiredRPMLeft = PID_update(rotationControllerLeft, goalAngleLeft, ENCODER_LEFT, timers_getTimeInUS());
        float desiredRPMRight = PID_update(rotationControllerRight, goalAngleRight, ENCODER_RIGHT, timers_getTimeInUS());

        motors_driveMotorLeft(desiredRPMLeft);
        motors_driveMotorRight(desiredRPMRight);
    }

    return goalReached;
}