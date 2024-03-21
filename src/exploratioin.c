#include "exploration.h"
#include "state.h"
#include "world.h"
#include "movement.h"
#include "timers.h"
#include "transformation.h"
#include "sensors.h"
#include "stdbool.h"
#include "config.h"
#include "moveCommands.h"
#include "timers.h"
#include "IO.h"
#include "UART.h"

#include "PLL.h"
#include <libpic30.h>

CommandList commands;

int addNextMove(){
    UART_TX1String("Adding next move\n");
    Vector2 position = state_getPosition();
    Direction direction = state_getDirection();

    Cell *currentCell = world_getCell(position.x, position.y);

    if ((currentCell->posX == MAZE_GOAL_X || currentCell->posX == (MAZE_SIZE - 1 - MAZE_GOAL_X)) && (currentCell->posY == MAZE_GOAL_Y || currentCell->posY == (MAZE_SIZE - 1 - MAZE_GOAL_Y))){
        IO_LED4 = LEDON;
        return 1;
    }
    // UART_TX1World(world_maze, currentCell->posX, currentCell->posY, direction);
    // char buffer[100];
    if (currentCell->explored == false){
        
        bool leftWall = (SENSOR_LEFT < 50);
        bool frontWall = (SENSOR_FRONT < 50);
        bool rightWall = (SENSOR_RIGHT < 50);
        
        // sprintf(buffer, "Left: %d, Front: %d, Right: %d\n", leftWall, frontWall, rightWall);
        // UART_TX1String(buffer);

        world_updateWalls(currentCell, direction, leftWall, frontWall, rightWall);
        world_floodFill(MAZE_GOAL_X, MAZE_GOAL_Y);
        currentCell->explored = true;

    }
    Direction nextDirection = world_getNextDirection(currentCell);

    UART_TX1String("Next direction: ");

    if (nextDirection == direction){
        moveCommands_append(&commands, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE));
        moveCommands_append(&commands, WAIT_MS(1000));
    }
    else if(nextDirection == (direction + 1) % 4){
        moveCommands_append(&commands, TURN_LEFT);
        moveCommands_append(&commands, WAIT_MS(1000));
        moveCommands_append(&commands, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE));
        moveCommands_append(&commands, WAIT_MS(1000));

    }
    else if(nextDirection == (direction + 2) % 4){
        moveCommands_append(&commands, TURN_AROUND);
        moveCommands_append(&commands, WAIT_MS(1000));
        moveCommands_append(&commands, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE));
        moveCommands_append(&commands, WAIT_MS(1000));
    }
    else if(nextDirection == (direction + 3) % 4){
        moveCommands_append(&commands, TURN_RIGHT);
        moveCommands_append(&commands, WAIT_MS(1000));
        moveCommands_append(&commands, MOVE_FORWARD_DISTANCE(MAZE_CELL_SIZE));
        moveCommands_append(&commands, WAIT_MS(1000));
    }

    return 0;
}

int exploration_callback(){
    if (moveCommands_executeAll(&commands)){
        return addNextMove();
    }
    return 0;
}

void exploration_exploreMaze(){
    movement_setRPM(80.0);
    moveCommands_init(&commands);
    timers_initTimerInMS(1, 5);
    timers_registerTimerCallback(1, &exploration_callback);
    timers_startTimer(1);
}