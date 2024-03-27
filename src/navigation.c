#include "navigation.h"
#include "IO.h"
#include "UART.h"
#include "config.h"
#include "moveCommands.h"
#include "movement.h"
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
int waitMSbetweenMoves = 400;

int addNextMove()
{
    IO_LED_AMBER = !IO_LED_AMBER;
    Vector2 position = state_getPosition();
    Direction direction = state_getDirection();

    Cell *currentCell = world_getCell(position.x, position.y);

    // UART_TX1ClearTerminal();
    UART_TX1World(world_maze, currentCell->posX, currentCell->posY, direction);

    if ((currentCell->posX == MAZE_GOAL_X0 || currentCell->posX == MAZE_GOAL_X1) && (currentCell->posY == MAZE_GOAL_Y0 || currentCell->posY == MAZE_GOAL_Y1))
    {
        IO_LED_GREEN = LEDON;
        UART_TX1String("-- Goal reached --\n");
        return 1;
    }

    if (currentCell->explored == false)
    {
        navigation_senseWalls(currentCell, direction);
        world_floodFill(MAZE_GOAL_X0, MAZE_GOAL_Y0, MAZE_GOAL_X1, MAZE_GOAL_Y1);
        currentCell->explored = true;
    }

    Direction nextDirection = world_getNextDirection(currentCell);

    // choose next move
    if (nextDirection == direction) // move forward
    {
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 1) % 4) // turn left
    {
        moveCommands_append(commmandList, TURN_LEFT);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 2) % 4) // turn around
    {
        moveCommands_append(commmandList, TURN_AROUND);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 3) % 4) // turn right
    {
        moveCommands_append(commmandList, TURN_RIGHT);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }

    return 0;
}

void navigation_senseWalls(Cell *currentCell, Direction direction)
{
    char buffer[64];
    sprintf(buffer, "Sensing walls at (%d, %d)\n", currentCell->posX, currentCell->posY);
    UART_TX1String(buffer);
    bool leftWall = (SENSOR_LEFT < 50);
    bool frontWall = (SENSOR_FRONT < 50);
    bool rightWall = (SENSOR_RIGHT < 50);
    world_updateWalls(currentCell, direction, leftWall, frontWall, rightWall);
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