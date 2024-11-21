#include "navigation.h"
#include "IO.h"
#include "UART.h"
#include "config/config.h"
#include "moveCommands.h"
#include "movement.h"
#include "path.h"
#include "sensors.h"
#include "state.h"
#include "timers.h"
#include "transformation.h"
#include "world.h"

#include "PLL.h"
#include <libpic30.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

CommandList *commmandList;
Path *path;

int waitMSbetweenMoves = 50;

int executeFastRun()
{
    int result = moveCommands_executeAll(commmandList);
    if (result) IO_LED2 = LEDON;
    return result;
}

Direction getNextDirection(Cell *currentCell, Cell *nextCell)
{
    if (currentCell->posX == nextCell->posX)
    {
        if (currentCell->posY < nextCell->posY)
            return EAST;
        else
            return WEST;
    }
    else if (currentCell->posY == nextCell->posY)
    {
        if (currentCell->posX < nextCell->posX)
            return SOUTH;
        else
            return NORTH;
    }
    return NORTH;
}

int isLeftSpacing(Cell *currentCell, Direction currentDirection)
{
    if (currentDirection == NORTH)
    {
        return !currentCell->west ? 1 : 0;
    }
    else if (currentDirection == EAST)
    {
        return !currentCell->north ? 1 : 0;
    }
    else if (currentDirection == SOUTH)
    {
        return !currentCell->east ? 1 : 0;
    }
    else if (currentDirection == WEST)
    {
        return !currentCell->south ? 1 : 0;
    }
    return false;
}

int isRightSpacing(Cell *currentCell, Direction currentDirection)
{
    if (currentDirection == NORTH)
    {
        return !currentCell->east ? 1 : 0;
    }
    else if (currentDirection == EAST)
    {
        return !currentCell->south ? 1 : 0;
    }
    else if (currentDirection == SOUTH)
    {
        return !currentCell->west ? 1 : 0;
    }
    else if (currentDirection == WEST)
    {
        return !currentCell->north ? 1 : 0;
    }
    return false;
}

bool isLeftTurn(Direction currentDirection, Direction nextDirection)
{
    if (currentDirection == NORTH)
    {
        return nextDirection == WEST;
    }
    else if (currentDirection == EAST)
    {
        return nextDirection == NORTH;
    }
    else if (currentDirection == SOUTH)
    {
        return nextDirection == EAST;
    }
    else if (currentDirection == WEST)
    {
        return nextDirection == SOUTH;
    }
    return false;
}

bool isRightTurn(Direction currentDirection, Direction nextDirection)
{
    if (currentDirection == NORTH)
    {
        return nextDirection == EAST;
    }
    else if (currentDirection == EAST)
    {
        return nextDirection == SOUTH;
    }
    else if (currentDirection == SOUTH)
    {
        return nextDirection == WEST;
    }
    else if (currentDirection == WEST)
    {
        return nextDirection == NORTH;
    }
    return false;
}

void createCommandsFromPath()
{
    movement_setRPM(CONTROL_FASTRUN_RPM);
    movement_actualBrakingDistance = BRAKING_DISTANCE * BRAKING_DISTANCE_FAST_RUN_MULTIPLIER;
    char buffer[64];
    Cell *currentCell = path->head;
    Cell *nextCell = currentCell->next;
    Direction currentDirection = getNextDirection(currentCell, nextCell);

    UART_TX1String("-- Creating commands from path --\n");

    sprintf(buffer, "Start direction: %d\n", MAZE_START_DIR);
    UART_TX1String(buffer);

    sprintf(buffer, "Current direction: %d\n", currentDirection);
    UART_TX1String(buffer);

    if (MAZE_START_DIR == (currentDirection + 1) % 4)
        moveCommands_append(commmandList, TURN_LEFT);
    else if (MAZE_START_DIR == (currentDirection + 2) % 4)
        moveCommands_append(commmandList, TURN_AROUND);
    else if (MAZE_START_DIR == (currentDirection + 3) % 4)
        moveCommands_append(commmandList, TURN_RIGHT);

    int leftSpacing = 0;
    int rightSpacing = 0;

    while (nextCell != NULL)
    {
        leftSpacing += isLeftSpacing(currentCell, currentDirection);
        rightSpacing += isRightSpacing(currentCell, currentDirection);

        Direction nextDirection = getNextDirection(currentCell, nextCell);

        if (currentDirection != nextDirection)
        {
            if (isLeftTurn(currentDirection, nextDirection))
            {
                moveCommands_append(commmandList, MOVE_FORWARD_SPACINGS_LEFT(leftSpacing));
                moveCommands_append(commmandList, WAIT_MS(20));
                moveCommands_append(commmandList, TURN_LEFT);
                moveCommands_append(commmandList, WAIT_MS(20));
            }
            else if (isRightTurn(currentDirection, nextDirection))
            {
                moveCommands_append(commmandList, MOVE_FORWARD_SPACINGS_RIGHT(rightSpacing));
                moveCommands_append(commmandList, WAIT_MS(20));
                moveCommands_append(commmandList, TURN_RIGHT);
                moveCommands_append(commmandList, WAIT_MS(20));
            }
            leftSpacing = 0;
            rightSpacing = 0;
        }
        if (nextCell->next == NULL)
        {
            if (isLeftSpacing(nextCell, nextDirection))
                moveCommands_append(commmandList, MOVE_FORWARD_SPACINGS_LEFT(leftSpacing));
            else if (isRightSpacing(nextCell, nextDirection))
                moveCommands_append(commmandList, MOVE_FORWARD_SPACINGS_RIGHT(rightSpacing));
            break;
        }
        currentCell = nextCell;
        nextCell = currentCell->next;
        currentDirection = nextDirection;
    }
    timers_registerTimerCallback(1, &executeFastRun);
}

int addNextMove()
{
    static bool reachedGoal = false;
    Vector2 position = state_getPosition();
    Direction direction = state_getDirection();
    Cell *currentCell = world_getCell(position.x, position.y);

    if (reachedGoal && currentCell->posX == MAZE_START_X && currentCell->posY == MAZE_START_Y)
    {
        if (direction == MAZE_START_DIR)
        {
            UART_TX1String("-- Start reached, stopping --\n");

            path_init(&path);
            bool success = path_findBestPath(path);
            if (!success)
                UART_TX1String("-- Path not found --\n");
            else
            {
                UART_TX1String("-- Path found --\n");
                createCommandsFromPath();
                UART_TX1String("-- Commands created --\n");
            }
            return 1;
        }
        else
        {
            IO_LED3 = LEDON;
            UART_TX1String("-- Start reached, turning to start direction --\n");

            if (MAZE_START_DIR == (direction + 1) % 4)
                moveCommands_append(commmandList, TURN_LEFT);
            else if (MAZE_START_DIR == (direction + 2) % 4)
                moveCommands_append(commmandList, TURN_AROUND);
            else if (MAZE_START_DIR == (direction + 3) % 4)
                moveCommands_append(commmandList, TURN_RIGHT);

            return 0;
        }
    }

    if (!reachedGoal && (currentCell->posX == MAZE_GOAL_X0 || currentCell->posX == MAZE_GOAL_X1) && (currentCell->posY == MAZE_GOAL_Y0 || currentCell->posY == MAZE_GOAL_Y1))
    {
        UART_TX1String("-- Goal reached, returning --\n");
        IO_LED4 = LEDON;
        reachedGoal = true;
    }

    navigation_senseWalls(currentCell, direction);
    world_floodFill(MAZE_GOAL_X0, MAZE_GOAL_Y0, MAZE_GOAL_X1, MAZE_GOAL_Y1, false);
    if (reachedGoal) world_floodFill(MAZE_START_X, MAZE_START_Y, MAZE_START_X, MAZE_START_Y, true);
    UART_TX1World(world_maze, currentCell->posX, currentCell->posY, direction, !reachedGoal);

    Direction nextDirection = world_getNextDirection(currentCell, reachedGoal);

    // choose next move
    if (nextDirection == direction) // move forward
    {
        UART_TX1String("Moving to next junction...");
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 1) % 4) // turn left
    {
        UART_TX1String("Turning left...");
        moveCommands_append(commmandList, TURN_LEFT);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        UART_TX1String("Moving to next junction...");
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 2) % 4) // turn around
    {
        // dead ends never appear in the path
        UART_TX1String("Turning around...");
        moveCommands_append(commmandList, TURN_AROUND);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        UART_TX1String("Moving to next junction...");
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 3) % 4) // turn right
    {
        UART_TX1String("Turning right...");
        moveCommands_append(commmandList, TURN_RIGHT);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        UART_TX1String("Moving to next junction...");
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }

    return 0;
}

void navigation_senseWalls(Cell *currentCell, Direction direction)
{
    // char buffer[64];
    // sprintf(buffer, "Sensing walls at (%d, %d)\n", currentCell->posX, currentCell->posY);
    // UART_TX1String(buffer);
    bool leftWall = (SENSOR_LEFT < SENSORS_WALL_THRESHOLD);
    bool frontWall = (SENSOR_FRONT < SENSORS_WALL_THRESHOLD);
    bool rightWall = (SENSOR_RIGHT < SENSORS_WALL_THRESHOLD);
    world_updateWalls(currentCell, direction, leftWall, frontWall, rightWall);
    currentCell->explored = true;
}

int navigation_callback()
{
    if (moveCommands_executeAll(commmandList))
    {
        return addNextMove();
    }
    return 0;
}

void navigation_startNavigationLoop(float rpm, int wait)
{
    movement_setRPM(rpm);
    waitMSbetweenMoves = wait;
    moveCommands_init(&commmandList);
    timers_initTimerInMS(1, 5);
    timers_registerTimerCallback(1, &navigation_callback);
    timers_startTimer(1);
}