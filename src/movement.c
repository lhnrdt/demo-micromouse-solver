#include "movement.h"
#include "PID.h"
#include "QEI.h"
#include "UART.h"
#include "boot.h"
#include "config/config.h"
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

PIDController offsetController;
PIDController rotationControllerLeft;
PIDController rotationControllerRight;
PIDController distanceController;

uint8_t leftSensor = 0;
uint8_t frontSensor = 0;
uint8_t rightSensor = 0;

float targetRPM = 100;

float movement_actualBrakingDistance = BRAKING_DISTANCE;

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

/**
 * @brief Calculates the correction RPM based on the sensor readings
 * @return The correction RPM
 */
float calulateCorrection()
{
    float offsetCorrection = 0.0; // The offset correction RPM
    float offsetError = 0.0;      // Calculate the offset error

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
    offsetCorrection = PID_update(&offsetController, 0, offsetError);

    return offsetCorrection;
}

/**
 * @brief Processes the sensor readings and calculates the correction RPM
 */
float processMeasurements()
{
    // clamp sensor readings to max good reading
    leftSensor = SENSOR_LEFT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_LEFT;
    frontSensor = SENSOR_FRONT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_FRONT;
    rightSensor = SENSOR_RIGHT >= SENSORS_MAX_GOOD_READING_MM ? 0 : SENSOR_RIGHT;

    float correction = calulateCorrection();
    return correction;
}

/**
 * @brief Controls the forward movement of the robot
 */
void movement_forwardControl(float desiredRPM)
{

    if (fabs(desiredRPM) > MOTORS_MAX_RPM * MOVEMENT_FORWARD_MAX_RPM_FACTOR)
    {
        // Limit the desired RPM to 85% of the maximum RPM, so the PID controller can correct the error
        desiredRPM = MOTORS_MAX_RPM * (desiredRPM < 0 ? -1 : 1) * MOVEMENT_FORWARD_MAX_RPM_FACTOR;
    }

    float correctionRPM = processMeasurements();

    float reducedRPM = desiredRPM; // default to desired RPM
    // decelerate, if needed to roughly reach target rpm at stopping points
    if (SENSOR_FRONT < movement_actualBrakingDistance + STOP_BEFORE_WALL_DISTANCE)
    {
        IO_LED1 = LEDON;
        float factor = (((float)SENSOR_FRONT - STOP_BEFORE_WALL_DISTANCE) / movement_actualBrakingDistance);
        factor = factor < 0.0 ? 0.0 : factor; // clamp to 0
        factor = factor > 1.0 ? 1.0 : factor; // clamp to 1
        reducedRPM = desiredRPM * factor;
        if (reducedRPM < SAFE_STOP_SPEED) reducedRPM = SAFE_STOP_SPEED; // clamp to safe stop speed
    }
    else
    {
        IO_LED1 = LEDOFF;
    }

    // Clamp the correction RPM, so that the maximum RPM is not exceeded
    float clampedCorrectionRPM = clampCorrection(correctionRPM);
    float desiredRPMLeft = reducedRPM + clampedCorrectionRPM;
    float desiredRPMRight = reducedRPM - clampedCorrectionRPM;

    // Drive the motors
    motors_driveLeft(desiredRPMLeft);
    motors_driveRight(desiredRPMRight);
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
    PID_init(
        &offsetController,
        MOVEMENT_PID_OFFSET_ID,
        MOVEMENT_PID_OFFSET_KP,
        MOVEMENT_PID_OFFSET_KI,
        MOVEMENT_PID_OFFSET_KD,
        MOVEMENT_PID_OFFSET_SMOOTHING,
        MOVEMENT_PID_OFFSET_MAX_ACC,
        MOVEMENT_PID_OFFSET_MAX_OUTPUT,
        -MOVEMENT_PID_OFFSET_MAX_OUTPUT,
        NULL);
    PID_init(
        &rotationControllerLeft,
        MOVEMENT_PID_ROTATION_LEFT_ID,
        MOVEMENT_PID_ROTATION_KP,
        MOVEMENT_PID_ROTATION_KI,
        MOVEMENT_PID_ROTATION_KD,
        MOVEMENT_PID_ROTATION_SMOOTHING,
        MOVEMENT_PID_ROTATION_MAX_ACC,
        MOVEMENT_PID_ROTATION_MAX_OUTPUT,
        -MOVEMENT_PID_ROTATION_MAX_OUTPUT,
        NULL);
    PID_init(
        &rotationControllerRight,
        MOVEMENT_PID_ROTATION_RIGHT_ID,
        MOVEMENT_PID_ROTATION_KP,
        MOVEMENT_PID_ROTATION_KI,
        MOVEMENT_PID_ROTATION_KD,
        MOVEMENT_PID_ROTATION_SMOOTHING,
        MOVEMENT_PID_ROTATION_MAX_ACC,
        MOVEMENT_PID_ROTATION_MAX_OUTPUT,
        -MOVEMENT_PID_ROTATION_MAX_OUTPUT,
        NULL);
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
    static bool goalReached = 1;

    if (goalReached)
    {
        leftEncoderAtStart = ENCODER_LEFT;
        rightEncoderAtStart = ENCODER_RIGHT;
        goalReached = 0;
        distanceController.setPoint = 0;
    }

    if (SENSOR_FRONT < STOP_BEFORE_WALL_DISTANCE)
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

    static bool goalReached = 1;
    static bool spacingActive = 0;
    static int spacingsReached = 0;

    static long leftEncoderAtStart = 0;
    static long rightEncoderAtStart = 0;

    static long leftEncoderAtLastSensingPoint = 0;
    static long rightEncoderAtLastSensingPoint = 0;

    static bool firstCell = false;

    static Cell *lastCell = NULL;

    // complete the move if there is a wall detected infront
    if (SENSOR_FRONT < STOP_BEFORE_WALL_DISTANCE)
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
    bool coordinatesIndicateNewCell = lastCell->posX != newCell->posX || lastCell->posY != newCell->posY;
    bool minDistanceDriven = checkMinDistance(leftEncoderAtLastSensingPoint, rightEncoderAtLastSensingPoint, WALL_SENSE_OFFSET_MM);

    if (coordinatesIndicateNewCell && minDistanceDriven)
    {
        leftEncoderAtLastSensingPoint = ENCODER_LEFT;
        rightEncoderAtLastSensingPoint = ENCODER_RIGHT;
        Direction direction = state_getDirection();
        lastCell = newCell;
        navigation_senseWalls(newCell, direction);
    }

    bool isSpacing;
    if (goalSpacings < 0)
    {
        isSpacing = SENSOR_LEFT >= SENSORS_WALL_THRESHOLD; // check left wall existance
    }
    else if (goalSpacings > 0)
    {
        isSpacing = SENSOR_RIGHT >= SENSORS_WALL_THRESHOLD; // check right wall existance
    }
    // if 0 move to the first spacing either left or right
    else if (goalSpacings == 0)
    {
        isSpacing = SENSOR_LEFT >= SENSORS_WALL_THRESHOLD || SENSOR_RIGHT >= SENSORS_WALL_THRESHOLD; // check left or right
    }

    // if we have reached the goal, reset the variables
    if (goalReached)
    {
        goalReached = 0;
        spacingsReached = 0;
        spacingActive = 0;
        firstCell = true;
    }

    // if we have reached a new cell, reset the first cell flag
    if (firstCell && !isSpacing) firstCell = false;

    // if we have reached a spacing, update the variables
    if (isSpacing && !spacingActive)
    {
        spacingActive = 1;
        spacingsReached++;
        leftEncoderAtStart = ENCODER_LEFT;
        rightEncoderAtStart = ENCODER_RIGHT;
        state_updatePosition();
    }

    // if we have left the spacing, check if the spacing was long enough to be counted
    else if (!isSpacing && spacingActive)
    {
        if (!checkMinDistance(leftEncoderAtStart, rightEncoderAtStart, MIN_GAP_WIDTH))
        {
            spacingsReached--;
        }
        spacingActive = 0;
    }

    float reducedSpeed = targetRPM;

    // if the right amount of spacings have been reached, complete the move
    if (((goalSpacings != 0 && spacingsReached == abs(goalSpacings)) || (goalSpacings == 0 && spacingsReached == 1)))
    {
        // once the spacing is reached, drive to the middle of the cell
        int distance = ((float)((ENCODER_LEFT - leftEncoderAtStart) + (ENCODER_RIGHT - rightEncoderAtStart)) / 2) * WHEEL_ANGLE_TO_DISTANCE;

        if (distance >= DISTANCE_AFTER_SPACING_MM - movement_actualBrakingDistance && SENSOR_FRONT >= movement_actualBrakingDistance + STOP_BEFORE_WALL_DISTANCE)
        {
            IO_LED1 = LEDON;
            // reduce speed linearly as we approach the center of the cell
            float factor = 1.0 - ((float)distance - (DISTANCE_AFTER_SPACING_MM - movement_actualBrakingDistance)) / movement_actualBrakingDistance;
            factor = factor < 0.0 ? 0.0 : factor; // clamp to 0
            factor = factor > 1.0 ? 1.0 : factor; // clamp to 1
            reducedSpeed = targetRPM * factor;
            if (reducedSpeed < SAFE_STOP_SPEED) reducedSpeed = SAFE_STOP_SPEED;
        }
        else
        {
            IO_LED1 = LEDOFF;
        }

        // if we are close enough to the center, complete the move
        if (distance > DISTANCE_AFTER_SPACING_MM)
        {
            goalReached = 1;
            motors_stop();
            UART_TX1String("Move complete, Spacing reached\n");
            state_snapToClosestCellCenter();
            return 1;
        }
    }
    movement_forwardControl(reducedSpeed);
    return 0;
}

/**
 * @brief motion primitive to turn the robot clockwise by a given angle (negative angle for counter-clockwise)
 * @param angle the angle in degrees
 */
int movement_turnClockwise(int angle)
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

/**
 * @brief motion primitive to wait for a given amount of time
 */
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