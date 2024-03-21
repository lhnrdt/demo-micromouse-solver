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

CommandList commandList;

int addNextMove(){
    Vector2 position = state_getPosition();
    Direction direction = state_getDirection();

    Cell *currentCell = world_getCell(position.x, position.y);

    if (currentCell.x == MAZE_GOAL_X || currentCell.x == (MAZE_SIZE - MAZE_GOAL_X)) && (currentCell.y == MAZE_GOAL_Y || currentCell.y == (MAZE_SIZE - MAZE_GOAL_Y)){
        return 1;
    }

    if (currentCell->explored == false){

        bool leftWall = (SENSOR_LEFT < 100);
        bool frontWall = (SENSOR_FRONT < 100);
        bool rightWall = (SENSOR_RIGHT < 100);

        world_updateWalls(currentCell, direction, leftWall, frontWall, rightWall);
        world_floodFill(MAZE_GOAL_X, MAZE_GOAL_Y);
        currentCell->explored = true;
    }
    
    Direction nextDirection = world_getNextDirection(currentCell);

    switch(nextDirection){
        case direction:
            moveCommands_append(&commandList, MOVE_FORWARD, 100.0, MAZE_CELL_SIZE, 0);
            break;
        case (direction + 1) % 4:
            moveCommands_append(&commandList, TURN, 90, 0, 0);
            moveCommands_append(&commandList, MOVE_FORWARD, 100.0, MAZE_CELL_SIZE, 0);
            break;
        case (direction + 2) % 4:
            moveCommands_append(&commandList, TURN, 180, 0, 0);
            moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, MAZE_CELL_SIZE);
            break;
        case (direction + 3) % 4:
            moveCommands_append(&commandList, TURN, -90, 0, 0);
            moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, MAZE_CELL_SIZE);
            break;
    }

    return 0;
}

int exploration_exploreMaze(){
    if (moveCommands_executeAll(&commandList)){
        return addNextMove();
    }
    return 0;
}