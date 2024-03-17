#include "movement.h"
#include "PID.h"
#include "QEI.h"
#include "UART.h"
#include "config.h"
#include "globalTimer.h"
#include "math.h"
#include "motors.h"
#include "sensors.h"
#include "stdint.h"
#include "timers.h"

#define COSINE_ANGLE 0.7071067
#define SINE_ANGLE 0.7071067

PIDController angleController;
PIDController offsetController;

PIDController rotationControllerLeft;
PIDController rotationControllerRight;

float movement_angleError = 0.0;
float movement_offsetError = 0.0;

/**
 * @brief Calculates the angle of the robot using the side and diagonal sensors
 * @param sideSensor The reading of the side sensor
 * @param diagonalSensor The reading of the diagonal sensor
 * @return The angle of the robot
 */
int calculateAngleError(int16_t sideSensor, int16_t diagonalSensor, float *angleError)
{
    if (sideSensor == SENSORS_MAX_GOOD_READING_MM || diagonalSensor == SENSORS_MAX_GOOD_READING_MM)
    {
        return 0;
    }
    // Calculate the sides of the triangle using the offsets
    float a = sideSensor + ROBOT_SENSOR_TRIANGLE_OFFSET_SIDE;
    float b = diagonalSensor + ROBOT_SENSOR_TRIANGLE_OFFSET_DIAG;

    // Calculate the opposite side of the triangle using the law of cosines
    float c = sqrt(pow(a, 2) + pow(b, 2) - 2 * a * b * COSINE_ANGLE);

    // Calculate the angle using the law of sines
    float angle = asin(a * SINE_ANGLE / c);
    // Calculate the angle error
    angle -= M_PI / 4;

    // Store in pointer
    *angleError = angle;
    return 1;
}

/**
 * @brief Calculates the offset of the robot using the side sensor and the angle
 * @param sideSensor The reading of the side sensor
 * @param angle The angle of the robot
 * @return The offset of the robot
 */
int calculateOffset(int16_t sideSensor, float angle, float *offsetError)
{
    if (sideSensor == SENSORS_MAX_GOOD_READING_MM)
    {
        return 0;
    }
    // Calculate the offset using the side sensor and the angle
    float offset = (sideSensor + ROBOT_SENSOR_CENTER_OFFSET_SIDE) * cos(angle);

    // Caluclate Distance from Center Line
    offset = offset - (MAZE_CELL_SIZE - MAZE_WALL_THICKNESS) / 2;

    // Store in pointer
    *offsetError = offset;
    return 1;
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

float processMeasurments()
{

    float angleCorrection = 0.0;  // The angle correction RPM
    float offsetCorrection = 0.0; // The offset correction RPM

    float angleErrorLeft = 0.0;  // The angle error for the left sensor
    float angleErrorRight = 0.0; // The angle error for the right sensor

    float angleError = 0.0; // The combined angle error

    int succesAngleLeft = calculateAngleError(SENSOR_LEFT, SENSOR_DIAG_LEFT, &angleErrorLeft);     // Calculate the angle error for the left sensor
    int succesAngleRight = calculateAngleError(SENSOR_RIGHT, SENSOR_DIAG_RIGHT, &angleErrorRight); // Calculate the angle error for the right sensor

    // If the angle error is calculated for both sensors, calculate the combined angle error
    if (succesAngleLeft && succesAngleRight)
    {
        angleError = (angleErrorLeft - angleErrorRight) / 2;
    }
    // If the angle error is calculated for the left sensor, use the left angle error
    else if (succesAngleLeft)
    {
        angleError = angleErrorLeft;
    }
    // If the angle error is calculated for the right sensor, use the right angle error
    else if (succesAngleRight)
    {
        angleError = -angleErrorRight;
    }

    float offsetError = 0.0; // Calculate the offset error

    // If there is a succesful angle error from either sensor, calculate the offset error using the angle error
    if (succesAngleLeft || succesAngleRight)
    {
        float offsetErrorLeft = 0.0;  // The offset error for the left sensor
        float offsetErrorRight = 0.0; // The offset error for the right sensor

        int succesOffsetLeft = calculateOffset(SENSOR_LEFT, angleErrorLeft, &offsetErrorLeft);     // Calculate the offset error for the left sensor
        int succesOffsetRight = calculateOffset(SENSOR_RIGHT, angleErrorRight, &offsetErrorRight); // Calculate the offset error for the right sensor

        // If the offset error is calculated for both sensors, calculate the combined offset error
        if (succesOffsetLeft && succesOffsetRight)
        {
            offsetError = (offsetErrorLeft - offsetErrorRight) / 2;
        }
        // If the offset error is calculated for the left sensor, use the left offset error
        else if (succesOffsetLeft)
        {
            offsetError = offsetErrorLeft;
        }
        // If the offset error is calculated for the right sensor, use the right offset error
        else if (succesOffsetRight)
        {
            offsetError = -offsetErrorRight;
        }

        angleCorrection = PID_update(&angleController, 0, angleError);
        offsetCorrection = PID_update(&offsetController, 0, offsetError);
    }
    else
    {
        if (SENSOR_LEFT != SENSORS_MAX_GOOD_READING_MM && SENSOR_RIGHT != SENSORS_MAX_GOOD_READING_MM)
        {
            offsetError = SENSOR_LEFT - SENSOR_RIGHT;
        }
        else if (SENSOR_LEFT != SENSORS_MAX_GOOD_READING_MM)
        {
            float offset = SENSOR_LEFT + ROBOT_SENSOR_CENTER_OFFSET_SIDE;
            offsetError = offset - (MAZE_CELL_SIZE - MAZE_WALL_THICKNESS) / 2;
        }
        else if (SENSOR_RIGHT != SENSORS_MAX_GOOD_READING_MM)
        {
            float offset = SENSOR_RIGHT + ROBOT_SENSOR_CENTER_OFFSET_SIDE;
            offsetError = -offset + (MAZE_CELL_SIZE - MAZE_WALL_THICKNESS) / 2;
        }
        PID_reset(&angleController);
        offsetCorrection = PID_update(&offsetController, 0, offsetError);
    }

    movement_angleError = angleError;
    movement_offsetError = offsetError;    

    return angleCorrection + offsetCorrection;
}

int checkMinDistance(long leftEncoderAtStart, long rightEncoderAtStart, int minDistance)
{
    int distance = ((float)((ENCODER_LEFT - leftEncoderAtStart) + (ENCODER_RIGHT - rightEncoderAtStart)) / 2) * WHEEL_ANGLE_TO_DISTANCE;
    return distance > minDistance;
}

void movement_init()
{
    PID_init(&angleController, MOVEMENT_PID_ANGLE_ID, MOVEMENT_PID_ANGLE_KP, MOVEMENT_PID_ANGLE_KI, MOVEMENT_PID_ANGLE_KD, MOVEMENT_PID_ANGLE_SMOOTHING, MOVEMENT_PID_ANGLE_MAX_ACC, MOVEMENT_PID_ANGLE_MAX_OUTPUT, -MOVEMENT_PID_ANGLE_MAX_OUTPUT);
    PID_init(&offsetController, MOVEMENT_PID_OFFSET_ID, MOVEMENT_PID_OFFSET_KP, MOVEMENT_PID_OFFSET_KI, MOVEMENT_PID_OFFSET_KD, MOVEMENT_PID_OFFSET_SMOOTHING, MOVEMENT_PID_OFFSET_MAX_ACC, MOVEMENT_PID_OFFSET_MAX_OUTPUT, -MOVEMENT_PID_OFFSET_MAX_OUTPUT);

    PID_init(&rotationControllerLeft, MOVEMENT_PID_ROTATION_LEFT_ID, MOVEMENT_PID_ROTATION_KP, MOVEMENT_PID_ROTATION_KI, MOVEMENT_PID_ROTATION_KD, MOVEMENT_PID_ROTATION_SMOOTHING, MOVEMENT_PID_ROTATION_MAX_ACC, MOVEMENT_PID_ROTATION_MAX_OUTPUT, -MOVEMENT_PID_ROTATION_MAX_OUTPUT);
    PID_init(&rotationControllerRight, MOVEMENT_PID_ROTATION_RIGHT_ID, MOVEMENT_PID_ROTATION_KP, MOVEMENT_PID_ROTATION_KI, MOVEMENT_PID_ROTATION_KD, MOVEMENT_PID_ROTATION_SMOOTHING, MOVEMENT_PID_ROTATION_MAX_ACC, MOVEMENT_PID_ROTATION_MAX_OUTPUT, -MOVEMENT_PID_ROTATION_MAX_OUTPUT);
}

int movement_forwardUntilSpacing(float desiredRPM, int mode, int spacings)
{
    if (mode == 0)
    {
        if (SENSOR_FRONT < 40)
        {
            motors_stop();
            return 1;
        }
    }
    else
    {
        static int goalReached = 1;
        static int spacingsReached = 0;
        static int spacingActive = 0;

        static long leftEncoderAtStart = 0;
        static long rightEncoderAtStart = 0;
        int isSpacing = (mode == 1) ? (SENSOR_LEFT == SENSORS_MAX_GOOD_READING_MM) : (SENSOR_RIGHT == SENSORS_MAX_GOOD_READING_MM);

        IO_LED1 = SENSOR_LEFT == SENSORS_MAX_GOOD_READING_MM ? LEDON : LEDOFF;
        IO_LED2 = SENSOR_RIGHT == SENSORS_MAX_GOOD_READING_MM ? LEDON : LEDOFF;

        if (goalReached)
        {
            goalReached = 0;
            spacingsReached = 0;
            spacingActive = 0;
        }
        if (isSpacing && !spacingActive)
        {
            spacingActive = 1;
            spacingsReached++;
            leftEncoderAtStart = ENCODER_LEFT;
            rightEncoderAtStart = ENCODER_RIGHT;
        }
        else if (!isSpacing && spacingActive)
        {
            if (!checkMinDistance(leftEncoderAtStart, rightEncoderAtStart, 130))
            {
                spacingsReached--;
            }
            spacingActive = 0;
        }

        if (spacingsReached == spacings && checkMinDistance(leftEncoderAtStart, rightEncoderAtStart, 90))
        {
            goalReached = 1;
            motors_stop();
            return 1;
        }
    }
    movement_forward(desiredRPM);
    return 0;
}

void movement_forward(float desiredRPM)
{

    if (fabs(desiredRPM) > MOTORS_MAX_RPM * MOVEMENT_FORWARD_MAX_RPM_FACTOR)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (desiredRPM < 0 ? -1 : 1) * MOVEMENT_FORWARD_MAX_RPM_FACTOR;
    }

    float correctionRPM = processMeasurments();

    // Clamp the correction RPM, so that the maximum RPM is not exceeded
    float clampedCorrectionRPM = clampCorrection(correctionRPM, desiredRPM);

    float desiredRPMLeft = desiredRPM + clampedCorrectionRPM;
    float desiredRPMRight = desiredRPM - clampedCorrectionRPM;

    // Drive the motors
    motors_driveLeft(desiredRPMLeft);
    motors_driveRight(desiredRPMRight);
}

int movement_TurnClockwise(float angle)
{
    static int goalReached = 1;     // 1 if the goal is reached, 0 otherwise
    static long goalAngleLeft = 0;  // The goal angle for the left motor
    static long goalAngleRight = 0; // The goal angle for the right motor

    // If the goal is reached, this is the first time the function is called
    if (goalReached)
    {
        goalReached = 0;                                                           // Set the goalReached flag to 0
        goalAngleLeft = ENCODER_LEFT + (long)(angle * ROTATION_TO_WHEEL_FACTOR);   // Calculate the goal angle for the left motor
        goalAngleRight = ENCODER_RIGHT - (long)(angle * ROTATION_TO_WHEEL_FACTOR); // Calculate the goal angle for the right motor

        // Reset the PID controllers
        PID_reset(&rotationControllerLeft);  // Reset the integrator for the left motor
        PID_reset(&rotationControllerRight); // Reset the integrator for the right motor

        motors_resetIntegralLeft();  // Reset the integrator for the left motor
        motors_resetIntegralRight(); // Reset the integrator for the right motor
    }

    float currentErrorLeft = (ENCODER_LEFT - goalAngleLeft);    // Calculate the current error for the left motor
    float currentErrorRight = (ENCODER_RIGHT - goalAngleRight); // Calculate the current error for the right motor

    // If the current error is less than the tolerance, the goal is reached
    if (fabs(currentErrorLeft) < MOVEMENT_ROTATION_TOLERANCE && fabs(currentErrorRight) < MOVEMENT_ROTATION_TOLERANCE)
    {
        goalReached = 1;
        motors_stop();
    }
    else
    {
        // Update the PID controllers
        float desiredRPMLeft = PID_update(&rotationControllerLeft, 0.0, currentErrorLeft);
        float desiredRPMRight = PID_update(&rotationControllerRight, 0.0, currentErrorRight);

        // Drive the motors
        motors_driveLeft(desiredRPMLeft);
        motors_driveRight(desiredRPMRight);
    }

    return goalReached;
}

int movement_waitInMS(float timeInMs)
{
    static unsigned long startTime = 0; // The start time of the wait
    static int goalReached = 1;         // 1 if the goal is reached, 0 otherwise

    // If the goal is reached, this is the first time the function is called
    if (goalReached)
    {
        goalReached = 0;                       // Set the goalReached flag to 0
        startTime = globalTimer_getTimeInUS(); // Get the current time
    }

    unsigned long currentTime = globalTimer_getTimeInUS(); // Get the current time
    unsigned long elapsedTime = currentTime - startTime;   // Calculate the elapsed time

    unsigned long timeInUS = timeInMs * MS_TO_US; // Convert the time to microseconds

    // If the time has passed, the goal is reached
    if (elapsedTime >= timeInUS)
    {
        goalReached = 1;
        return 1;
    }

    return 0;
}