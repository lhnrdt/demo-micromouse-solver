#include "exploration.h"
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
    UART_TX1String("Move Complete\n");
    Vector2 position = state_getPosition();
    Direction direction = state_getDirection();

    Cell *currentCell = world_getCell(position.x, position.y);

    // UART_TX1ClearTerminal();
    UART_TX1World(world_maze, currentCell->posX, currentCell->posY, direction);

    if ((currentCell->posX == MAZE_GOAL_X || currentCell->posX == (MAZE_SIZE - 1 - MAZE_GOAL_X)) && (currentCell->posY == MAZE_GOAL_Y || currentCell->posY == (MAZE_SIZE - 1 - MAZE_GOAL_Y)))
    {
        IO_LED_GREEN = LEDON;
        UART_TX1String("-- Goal reached --\n");
        return 1;
    }

    if (currentCell->explored == false)
    {
        exploration_senseWalls(currentCell, direction);
        world_floodFill(MAZE_GOAL_X, MAZE_GOAL_Y);
        currentCell->explored = true;
    }

    Direction nextDirection = world_getNextDirection(currentCell);

    // choose next move
    if (nextDirection == direction) // move forward
    {
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 1) % 4) // turn left
    {
        moveCommands_append(commmandList, TURN_LEFT);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 2) % 4) // turn around
    {
        moveCommands_append(commmandList, TURN_AROUND);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 3) % 4) // turn right
    {
        moveCommands_append(commmandList, TURN_RIGHT);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }

    return 0;
}

void exploration_senseWalls(Cell *currentCell, Direction direction)
{
    char buffer[64];
    sprintf(buffer, "Sensing walls at (%d, %d)\n", currentCell->posX, currentCell->posY);
    UART_TX1String(buffer);
    bool leftWall = (SENSOR_LEFT < 50);
    bool frontWall = (SENSOR_FRONT < 50);
    bool rightWall = (SENSOR_RIGHT < 50);
    world_updateWalls(currentCell, direction, leftWall, frontWall, rightWall);
}

int exploration_callback()
{
    if (moveCommands_executeAll(commmandList))
    {
        return addNextMove();
    }
    return 0;
}

void exploration_exploreMaze(float rpm, int wait)
{
    movement_setRPM(rpm);
    waitMSbetweenMoves = wait;
    moveCommands_init(&commmandList);
    timers_initTimerInMS(1, 5);
    timers_registerTimerCallback(1, &exploration_callback);
    timers_startTimer(1);
}