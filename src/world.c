#include "world.h"
#include <stdint.h>
#include "config.h"
#include "state.h"
#include "stdlib.h"

// TOP = 0b1000
// RIGHT = 0b0100
// BOTTOM = 0b0010
// LEFT = 0b0001

static Cell* world[MAZE_SIZE][MAZE_SIZE];

void world_init(void)
{
    // Allocate memory for the world
    for(int i = 0; i < MAZE_SIZE; i++)
    {
        for(int j = 0; j < MAZE_SIZE; j++)
        {
            world[i][j] = (Cell*)malloc(sizeof(Cell));
            world[i][j]->north = false;
            world[i][j]->west = false;
            world[i][j]->east = false;
            world[i][j]->south = false;
        }
    }

    // Set the border cells to have all walls
    for(int i = 0; i < MAZE_SIZE; i++)
    {
        world[0][i]->north = true;
        world[MAZE_SIZE-1][i]->south = true;
        world[i][0]->west = true;
        world[i][MAZE_SIZE-1]->east = true;
    }
}

Cell* world_getCell(float x, float y)
{
    int i = (x + MAZE_CELL_SIZE * 0.5) / MAZE_CELL_SIZE;
    int j = (y + MAZE_CELL_SIZE * 0.5) / MAZE_CELL_SIZE;

    if (i < 0 || i >= MAZE_SIZE || j < 0 || j >= MAZE_SIZE)
    {
        return NULL;
    }
    return world[i][j];
} 


