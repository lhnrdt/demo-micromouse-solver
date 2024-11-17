#ifndef WORLD_H
#define WORLD_H
#include "config/config.h"
#include "state.h"

#include <stdbool.h>
#include <stddef.h>

typedef struct Cell
{
    bool north;
    bool east;
    bool south;
    bool west;
    bool explored;
    bool visited;
    unsigned int distanceToGoal;
    unsigned int distanceToStart;
    int posX;
    int posY;
    struct Cell *next;
    struct Cell *previous;
} Cell;

extern Cell *world_maze[MAZE_SIZE][MAZE_SIZE];

/**
 * @brief Initialize the world
 *
 */
void world_init(void);

/**
 * @brief Get a cell from the world
 *
 */
Cell *world_getCell(float xmm, float ymm);

/**
 * @brief Set the walls of a cell
 *
 */
void world_setWalls(int x, int y, bool north, bool east, bool south, bool west);

/**
 * @brief Get the adjacent cells of a cell
 *
 */
size_t world_getAdjacent(Cell *cell, Cell *adjacent[4]);

/**
 * @brief Flood fill the world
 *
 */
void world_floodFill(int goalX0, int goalY0, int goalX1, int goalY1, bool goalReached);

/**
 * @brief Destroy the world
 *
 */
void world_destroy(void);

Direction world_getNextDirection(Cell *cell, bool reachedGoal);
void world_updateWalls(Cell *cell, Direction direction, bool left, bool front, bool right);


void world_resetForDjikstra();

#endif // WORLD_H