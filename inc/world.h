#ifndef WORLD_H
#define WORLD_H
#include "config.h"
#include "stdbool.h"

typedef struct Cell
{
    bool north;
    bool east;
    bool south;
    bool west;
    bool visited;
    unsigned int distance;
    int posX;
    int posY;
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
 * @brief Get the adjacent cells of a cell
 *
 */
void *world_getAdjacent(Cell *cell, Cell **adjacent);

/**
 * @brief Flood fill the world
 *
 */
void world_floodFill(int goalX, int goalY);

/**
 * @brief Destroy the world
 *
 */
void world_destroy(void);

#endif // WORLD_H