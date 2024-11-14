/**
 * @file mazeConfig.h
 */

#ifndef MAZE_H
#define MAZE_H

/* Maze Defines */
#define MAZE_SIZE 6              // Number of rows and columns in the maze
#define MAZE_CELL_SIZE 180.0     // Size of the cells [mm]
#define MAZE_WALL_THICKNESS 12.0 // Thickness of the walls [mm]
#define MAZE_GOAL_X0 2           // X coordinate of the goal regions bottom left corner
#define MAZE_GOAL_Y0 2           // Y coordinate of the goal regions bottom left corner
#define MAZE_GOAL_X1 3           // X coordinate of the goal regions top right corner
#define MAZE_GOAL_Y1 3           // Y coordinate of the goal regions top right corner

#define MAZE_START_X 0
#define MAZE_START_Y 0
#define MAZE_START_DIR SOUTH

#endif /* MAZE_H */