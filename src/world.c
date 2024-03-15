#include "world.h"
#include <stdint.h>
#include "config.h"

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
            world[i][j]->up = false;
            world[i][j]->right = false;
            world[i][j]->down = false;
            world[i][j]->left = false;
        }
    }

    // Set the border cells to have all walls
    for(int i = 0; i < MAZE_SIZE; i++)
    {
        world[0][i]->up = true;
        world[MAZE_SIZE-1][i]->down = true;
        world[i][0]->left = true;
        world[i][MAZE_SIZE-1]->right = true;
    }
}

Cell* world_getCell(float x, float y)
{
    int i = x / MAZE_CELL_SIZE;
    int j = y / MAZE_CELL_SIZE;

    if (i )
    return world[i][j];
} 