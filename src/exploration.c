#include "exploration.h"
#include "IO.h"
#include "UART.h"
#include "config.h"
#include "moveCommands.h"
#include "movement.h"
#include "sensors.h"
#include "state.h"
#include "stdbool.h"
#include "timers.h"
#include "transformation.h"
#include "world.h"

#include "PLL.h"
#include <libpic30.h>
#include <stdio.h>
#include <stdlib.h>

CommandList *commmandList;

int addNextMove()
{
    IO_LED_AMBER = !IO_LED_AMBER;
    UART_TX1String("Adding next move\n");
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

        bool leftWall = (SENSOR_LEFT < 50);
        bool frontWall = (SENSOR_FRONT < 50);
        bool rightWall = (SENSOR_RIGHT < 50);

        world_updateWalls(currentCell, direction, leftWall, frontWall, rightWall);
        world_floodFill(MAZE_GOAL_X, MAZE_GOAL_Y);
        currentCell->explored = true;
    }

    Direction nextDirection = world_getNextDirection(currentCell);

    // questionable distance correction to make sure the robot is in the center of the cell
    int distance_correction = 0;
    if (direction % 2 == 0)
    {
        distance_correction = (int)currentCell->posX * (int)MAZE_CELL_SIZE - (int)position.x;
    }
    else
    {
        distance_correction = (int)currentCell->posY * (int)MAZE_CELL_SIZE - (int)position.y;
    }

    // Clamp the distance correction to a maximum of 30 mm
    if (abs(distance_correction) > 30)
    {
        distance_correction = 30;
    }

    char buffer[64];
    sprintf(buffer, "Moving %d mm in direction %d from (%f,%f)\n", (int)MAZE_CELL_SIZE - distance_correction, nextDirection, (double)position.x, (double)position.y);
    UART_TX1String(buffer);

    if (nextDirection == direction)
    {
        moveCommands_append(commmandList, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE - distance_correction));
        moveCommands_append(commmandList, WAIT_MS(500));
    }
    else if (nextDirection == (direction + 1) % 4)
    {
        moveCommands_append(commmandList, TURN_LEFT);
        moveCommands_append(commmandList, WAIT_MS(500));
        moveCommands_append(commmandList, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE - distance_correction));
        moveCommands_append(commmandList, WAIT_MS(500));
    }
    else if (nextDirection == (direction + 2) % 4)
    {
        moveCommands_append(commmandList, TURN_AROUND);
        moveCommands_append(commmandList, WAIT_MS(500));
        moveCommands_append(commmandList, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE - distance_correction - BRAKING_DISTANCE));
        moveCommands_append(commmandList, WAIT_MS(500));
    }
    else if (nextDirection == (direction + 3) % 4)
    {
        moveCommands_append(commmandList, TURN_RIGHT);
        moveCommands_append(commmandList, WAIT_MS(500));
        moveCommands_append(commmandList, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE - distance_correction - BRAKING_DISTANCE));
        moveCommands_append(commmandList, WAIT_MS(500));
    }

    return 0;
}

int exploration_callback()
{
    if (moveCommands_executeAll(commmandList))
    {
        return addNextMove();
    }
    return 0;
}

void exploration_exploreMaze()
{
    movement_setRPM(80.0);
    moveCommands_init(&commmandList);
    timers_initTimerInMS(1, 5);
    timers_registerTimerCallback(1, &exploration_callback);
    timers_startTimer(1);
}