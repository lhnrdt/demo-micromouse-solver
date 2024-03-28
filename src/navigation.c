#include "navigation.h"
#include "IO.h"
#include "UART.h"
#include "config.h"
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

int waitMSbetweenMoves = 400;

int addNextMove()
{
    static bool reachedGoal = false;
    IO_LED_AMBER = !IO_LED_AMBER;
    Vector2 position = state_getPosition();
    Direction direction = state_getDirection();
    Cell *currentCell = world_getCell(position.x, position.y);

    // UART_TX1ClearTerminal();
    UART_TX1World(world_maze, currentCell->posX, currentCell->posY, direction, !reachedGoal);

    if (reachedGoal && currentCell->posX == 0 && currentCell->posY == 0)
    {
        IO_LED_GREEN = LEDON;
        UART_TX1String("-- Start reached, stopping --\n");
        return 1;
    }

    if (!reachedGoal && (currentCell->posX == MAZE_GOAL_X0 || currentCell->posX == MAZE_GOAL_X1) && (currentCell->posY == MAZE_GOAL_Y0 || currentCell->posY == MAZE_GOAL_Y1))
    {
        path_push(&path, currentCell);
        UART_TX1String("-- Goal reached, returning --\n");
        UART_TX1Path(path);
        reachedGoal = true;
    }

    if (!reachedGoal && !currentCell->explored)
    {
        navigation_senseWalls(currentCell, direction);
        world_floodFill(MAZE_GOAL_X0, MAZE_GOAL_Y0, MAZE_GOAL_X1, MAZE_GOAL_Y1, false);
        currentCell->explored = true;
    }

    if (reachedGoal)
    {
        world_floodFill(0, 0, 0, 0, true);

        if (!currentCell->explored) // explore the maze
        {
            world_floodFill(MAZE_GOAL_X0, MAZE_GOAL_Y0, MAZE_GOAL_X1, MAZE_GOAL_Y1, false);
            navigation_senseWalls(currentCell, direction);
            currentCell->explored = true;
        }
    }

    Direction nextDirection = world_getNextDirection(currentCell, reachedGoal);

    // choose next move
    if (nextDirection == direction) // move forward
    {
        if (!reachedGoal) path_pushOrPopIfSame(&path, currentCell);
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 1) % 4) // turn left
    {
        if (!reachedGoal) path_pushOrPopIfSame(&path, currentCell);

        moveCommands_append(commmandList, TURN_LEFT);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 2) % 4) // turn around
    {
        // dead ends never appear in the path
        moveCommands_append(commmandList, TURN_AROUND);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
        moveCommands_append(commmandList, MOVE_FORWARD_TO_JUNCTION);
        if (waitMSbetweenMoves > 0) moveCommands_append(commmandList, WAIT_MS(waitMSbetweenMoves));
    }
    else if (nextDirection == (direction + 3) % 4) // turn right
    {

        if (!reachedGoal) path_pushOrPopIfSame(&path, currentCell);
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
    path = path_create();
    timers_initTimerInMS(1, 5);
    timers_registerTimerCallback(1, &navigation_callback);
    timers_startTimer(1);
}