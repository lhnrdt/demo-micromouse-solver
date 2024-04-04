#include "movement.h"
#include "PID.h"
#include "QEI.h"
#include "UART.h"
#include "boot.h"
#include "config.h"
#include "globalTimer.h"
#include "motors.h"
#include "navigation.h"
#include "sensors.h"
#include "state.h"
#include "timers.h"
#include "transformation.h"
#include "world.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#define COSINE_ANGLE 0.7071067
#define SINE_ANGLE 0.7071067

PIDController angleController;
PIDController offsetController;

PIDController rotationControllerLeft;
PIDController rotationControllerRight;

PIDController distanceController;

uint8_t leftSensor = 0;
uint8_t diagonalLeftSensor = 0;
uint8_t frontSensor = 0;
uint8_t diagonalRightSensor = 0;
uint8_t rightSensor = 0;

float targetRPM = 100;

/**
 * @brief Calculates the angle of the robot using the side and diagonal sensors
 * @param sideSensor The reading of the side sensor
 * @param diagonalSensor The reading of the diagonal sensor
 * @return The angle of the robot
 */
int calculateAngleError(int16_t sideSensor, int16_t diagonalSensor, float *angleError)
{
    if (!sideSensor || !diagonalSensor)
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
    if (!sideSensor)
    {
        return 0;
    }
    // Calculate the offset using the side sensor and the angle
    float offset = (sideSensor + ROBOT_SENSOR_CENTER_OFFSET_SIDE) * cos(angle);

    // Calculate the offset of the robot center
    offset = offset + sin(angle) * ROBOT_SENSOR_AXIS_OFFSET;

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
float clampCorrection(float correctionRPM)
{
    // Check if the correction RPM is greater than the maximum RPM
    if (fabs(correctionRPM) + fabs(targetRPM) > MOTORS_MAX_RPM)
    {
        // Limit the correction RPM to the maximum RPM minus the desired RPM and multiply by -1 if the desired RPM is negative else by 1
        float clampedCorrectionRPM = (MOTORS_MAX_RPM - fabs(targetRPM)) * (correctionRPM < 0 ? -1 : 1);
        return clampedCorrectionRPM;
    }
    return correctionRPM;
}

float calulateCorrection()
{
    float angleCorrection = 0.0;  // The angle correction RPM
    float offsetCorrection = 0.0; // The offset correction RPM

    float angleErrorLeft = 0.0;  // The angle error for the left sensor
    float angleErrorRight = 0.0; // The angle error for the right sensor

    float angleError = 0.0; // The combined angle error

    int successAngleLeft = calculateAngleError(leftSensor, diagonalLeftSensor, &angleErrorLeft);     // Calculate the angle error for the left sensor
    int successAngleRight = calculateAngleError(rightSensor, diagonalRightSensor, &angleErrorRight); // Calculate the angle error for the right sensor

    // If the angle error is calculated for both sensors, calculate the combined angle error
    if (successAngleLeft && successAngleRight)
    {
        angleError = (angleErrorLeft - angleErrorRight) / 2;
        if (fabs(angleErrorLeft + angleErrorRight) < 0.2)
        {
            state_resetAngleError(angleError);
        }
    }
    // If the angle error is calculated for the left sensor, use the left angle error
    else if (successAngleLeft)
    {
        angleError = angleErrorLeft;
    }
    // If the angle error is calculated for the right sensor, use the right angle error
    else if (successAngleRight)
    {
        angleError = -angleErrorRight;
    }

    float offsetError = 0.0; // Calculate the offset error

    // If there is a succesful angle error from either sensor, calculate the offset error using the angle error
    if (successAngleLeft || successAngleRight)
    {

        float offsetErrorLeft = 0.0;  // The offset error for the left sensor
        float offsetErrorRight = 0.0; // The offset error for the right sensor

        int successOffsetLeft = calculateOffset(leftSensor, angleErrorLeft, &offsetErrorLeft);     // Calculate the offset error for the left sensor
        int successOffsetRight = calculateOffset(rightSensor, angleErrorRight, &offsetErrorRight); // Calculate the offset error for the right sensor

        // If the offset error is calculated for both sensors, calculate the combined offset error
        if (successOffsetLeft && successOffsetRight)
        {
            offsetError = (offsetErrorLeft - offsetErrorRight) / 2;
        }
        // If the offset error is calculated for the left sensor, use the left offset error
        else if (successOffsetLeft)
        {
            offsetError = offsetErrorLeft;
        }
        // If the offset error is calculated for the right sensor, use the right offset error
        else if (successOffsetRight)
        {
            offsetError = -offsetErrorRight;
        }

        angleCorrection = PID_update(&angleController, 0, angleError);
        offsetCorrection = PID_update(&offsetController, 0, offsetError);
        // state_resetLateralOdometryError(offsetError);
    }
    else
    {
        if (leftSensor && rightSensor)
        {
            offsetError = leftSensor - rightSensor;
        }
        else if (leftSensor)
        {
            float offset = leftSensor + ROBOT_SENSOR_CENTER_OFFSET_SIDE;
            offsetError = offset - (MAZE_CELL_SIZE - MAZE_WALL_THICKNESS) / 2;
        }
        else if (rightSensor)
        {
            float offset = rightSensor + ROBOT_SENSOR_CENTER_OFFSET_SIDE;
            offsetError = -offset + (MAZE_CELL_SIZE - MAZE_WALL_THICKNESS) / 2;
        }
        PID_reset(&angleController);
        offsetCorrection = PID_update(&offsetController, 0, offsetError);

        // state_resetLateralOdometryError(offsetError);
    }

    return angleCorrection + offsetCorrection;
}

float processMeasurements()
{
    // preProcessSensors();

    leftSensor = SENSOR_LEFT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_LEFT;
    diagonalLeftSensor = SENSOR_DIAG_LEFT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_DIAG_LEFT;
    frontSensor = SENSOR_FRONT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_FRONT;
    diagonalRightSensor = SENSOR_DIAG_RIGHT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_DIAG_RIGHT;
    rightSensor = SENSOR_RIGHT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_RIGHT;

    float correction = calulateCorrection();
    return correction;
}

void movement_forwardControl(float desiredRPM)
{

    if (fabs(desiredRPM) > MOTORS_MAX_RPM * MOVEMENT_FORWARD_MAX_RPM_FACTOR)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (desiredRPM < 0 ? -1 : 1) * MOVEMENT_FORWARD_MAX_RPM_FACTOR;
    }
    float correctionRPM = processMeasurements();

    // Clamp the correction RPM, so that the maximum RPM is not exceeded
    float clampedCorrectionRPM = clampCorrection(correctionRPM);

    float desiredRPMLeft = desiredRPM + clampedCorrectionRPM;
    float desiredRPMRight = desiredRPM - clampedCorrectionRPM;

    float safteyFactor = 1.0;

    if (SENSOR_FRONT < MOVEMENTS_SAFE_DISTANCE_MM)
    {
        safteyFactor = 0.5 + 0.5 * (SENSOR_FRONT / MOVEMENTS_SAFE_DISTANCE_MM);
    }

    // Drive the motors
    motors_driveLeft(desiredRPMLeft * safteyFactor);
    motors_driveRight(desiredRPMRight * safteyFactor);
}

/**
 * @brief Checks if the robot has moved the desired distance
 * @param leftEncoderAtStart The left encoder value at the start of the movement
 * @param rightEncoderAtStart The right encoder value at the start of the movement
 * @param minDistance The minimum distance the robot should move
 * @return 1 if the robot has moved the desired distance, 0 otherwise

*/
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

    PID_init(&distanceController, MOVEMENT_PID_DISTANCE_ID, MOVEMENT_PID_DISTANCE_KP, MOVEMENT_PID_DISTANCE_KI, MOVEMENT_PID_DISTANCE_KD, MOVEMENT_PID_DISTANCE_SMOOTHING, MOVEMENT_PID_DISTANCE_MAX_ACC, targetRPM, -targetRPM);
}

void movement_setRPM(float desiredRPM)
{
    if (fabs(desiredRPM) > MOTORS_MAX_RPM * MOVEMENT_FORWARD_MAX_RPM_FACTOR)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (desiredRPM < 0 ? -1 : 1) * MOVEMENT_FORWARD_MAX_RPM_FACTOR;
    }
    targetRPM = desiredRPM;
    distanceController.maxOutput = targetRPM;
    distanceController.minOutput = -targetRPM;
}

int movement_forwardUntilDistance(int distance)
{
    static long leftEncoderAtStart = 0;
    static long rightEncoderAtStart = 0;
    static int goalReached = 1;

    if (goalReached)
    {
        leftEncoderAtStart = ENCODER_LEFT;
        rightEncoderAtStart = ENCODER_RIGHT;
        goalReached = 0;
        distanceController.setPoint = 0;
    }

    if (SENSOR_FRONT < STOP_DISTANCE_THRESHOLD_MM)
    {
        motors_stop();
        return 1;
    }

    if (checkMinDistance(leftEncoderAtStart, rightEncoderAtStart, distance))
    {
        motors_stop();
        goalReached = 1;
        return 1;
    }

    movement_forwardControl(targetRPM);
    return 0;
}

int movement_forwardUntilSpacing(int goalSpacings)
{
    // a negative number counts spacings on the left
    // a positive number counts spacings on the right
    // a zero relates to either one wall left or one wall right

    static int goalReached = 1;
    static int spacingsReached = 0;
    static int spacingActive = 0;

    static long leftEncoderAtStart = 0;
    static long rightEncoderAtStart = 0;

    static long leftEncoderAtLastSensingPoint = 0;
    static long rightEncoderAtLastSensingPoint = 0;

    static bool firstCell = false;

    static Cell *lastCell = NULL;

    // complete the move if there is a wall detected infront
    if (SENSOR_FRONT < STOP_DISTANCE_THRESHOLD_MM)
    {
        goalReached = 1;
        motors_stop();
        if (!checkMinDistance(leftEncoderAtLastSensingPoint, rightEncoderAtLastSensingPoint, 1))
        {
            UART_TX1String("Error: unexpected wall in movement_forwadUntilSpacing\n");
            while (1) {};
        }
        UART_TX1String("Move complete, Wall detected\n");
        state_snapToClosestCellCenter();
        return 1;
    }

    Vector2 newPosition = state_getPosition();
    Cell *newCell = world_getCell(newPosition.x, newPosition.y);

    // if we have reached a new cell, detect new walls
    if (
        (lastCell->posX != newCell->posX || lastCell->posY != newCell->posY) &&
        checkMinDistance(leftEncoderAtLastSensingPoint, rightEncoderAtLastSensingPoint, WALL_SENSE_OFFSET_MM) // measure 75 mm after encountering a new cell
    )
    {
        leftEncoderAtLastSensingPoint = ENCODER_LEFT;
        rightEncoderAtLastSensingPoint = ENCODER_RIGHT;
        Direction direction = state_getDirection();
        lastCell = newCell;
        navigation_senseWalls(newCell, direction);
    }

    bool isSpacing;
    if (goalSpacings < 0)
        isSpacing = SENSOR_LEFT >= SENSORS_MAX_GOOD_READING_MM; // check left wall existance
    else if (goalSpacings > 0)
        isSpacing = SENSOR_RIGHT >= SENSORS_MAX_GOOD_READING_MM; // check right wall existance

    // if 0 move to the first spacing either left or right
    else if (goalSpacings == 0)
        isSpacing = SENSOR_LEFT >= SENSORS_MAX_GOOD_READING_MM || SENSOR_RIGHT >= SENSORS_MAX_GOOD_READING_MM; // check left or right

    if (goalReached)
    {
        goalReached = 0;
        spacingsReached = 0;
        spacingActive = 0;
        firstCell = true;
    }
    if (firstCell && !isSpacing) firstCell = false;
    if (isSpacing && !spacingActive)
    {
        spacingActive = 1;
        spacingsReached++;
        leftEncoderAtStart = ENCODER_LEFT;
        rightEncoderAtStart = ENCODER_RIGHT;
        state_updatePosition();
    }
    else if (!isSpacing && spacingActive)
    {
        if (!checkMinDistance(leftEncoderAtStart, rightEncoderAtStart, 90))
        {
            spacingsReached--;
        }
        spacingActive = 0;
    }
    float brakeFactor = 1.0;

    if (((goalSpacings != 0 && spacingsReached == abs(goalSpacings)) || (goalSpacings == 0 && spacingsReached == 1))){
        int distance = ((float)((ENCODER_LEFT - leftEncoderAtStart) + (ENCODER_RIGHT - rightEncoderAtStart)) / 2) * WHEEL_ANGLE_TO_DISTANCE;
        if (SENSOR_FRONT > MOVEMENTS_SAFE_DISTANCE_MM && !firstCell)
        {
            brakeFactor = 1.0 - (0.5 / (float)DISTANCE_AFTER_SPACING_MM) * (float)distance;
        }
        if (distance > DISTANCE_AFTER_SPACING_MM){
            {
                goalReached = 1;
                motors_stop();
                UART_TX1String("Move complete, Spacing reached\n");
                state_snapToClosestCellCenter();
                return 1;
            }
        }
    }
    movement_forwardControl(targetRPM * brakeFactor);
    return 0;
}

int movement_TurnClockwise(int angle)
{
    static int goalReached = 1;     // 1 if the goal is reached, 0 otherwise
    static long goalAngleLeft = 0;  // The goal angle for the left motor
    static long goalAngleRight = 0; // The goal angle for the right motor

    if (goalReached)
    { // Limit the maximum deltaTime to 5ms

        goalReached = 0;                                                                  // Set the goalReached flag to 0
        goalAngleLeft = ENCODER_LEFT + (long)((float)angle * ROTATION_TO_WHEEL_FACTOR);   // Calculate the goal angle for the left motor
        goalAngleRight = ENCODER_RIGHT - (long)((float)angle * ROTATION_TO_WHEEL_FACTOR); // Calculate the goal angle for the right motor

        // Reset the PID controllers
        PID_reset(&rotationControllerLeft);  // Reset the integrator for the left motor
        PID_reset(&rotationControllerRight); // Reset the integrator for the right motor
    }

    float currentErrorLeft = (ENCODER_LEFT - goalAngleLeft);    // Calculate the current error for the left motor
    float currentErrorRight = (ENCODER_RIGHT - goalAngleRight); // Calculate the current error for the right motor

    // If the current error is less than the tolerance, the goal is reached
    if (fabs(currentErrorLeft) < MOVEMENT_ROTATION_TOLERANCE && fabs(currentErrorRight) < MOVEMENT_ROTATION_TOLERANCE)
    {
        goalReached = 1;
        motors_stop();
        UART_TX1String("Turn complete.\n");
        return 1;
    }
    // Update the PID controllers
    float desiredRPMLeft = PID_update(&rotationControllerLeft, 0.0, currentErrorLeft);
    float desiredRPMRight = PID_update(&rotationControllerRight, 0.0, currentErrorRight);

    // Drive the motors
    motors_driveLeft(desiredRPMLeft);
    motors_driveRight(desiredRPMRight);

    return 0;
}

int movement_waitInMS(int timeInMs)
{
    static unsigned long startTime = 0; // The start time of the wait
    static int goalReached = 1;         // 1 if the goal is reached, 0 otherwise

    if (goalReached)

    { // Limit the maximum deltaTime to 5ms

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
        PID_reset(&rotationControllerLeft);  // Reset the integrator for the left motor
        PID_reset(&rotationControllerRight); // Reset the integrator for the right motor
        return 1;
    }

    return 0;
}