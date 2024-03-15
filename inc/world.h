#ifndef WORLD_H
#define WORLD_H
#include "stdbool.h"

typedef struct{
    bool up;
    bool left;
    bool down;
    bool right;
} Cell;

/**
 * @brief Initialize the world
 * 
 */
world_init(void);


/**
 * @brief Get a cell from the world
 * 
 * @param x The x coordinate of the cell
 * @param y The y coordinate of the cell
 * @return Cell* A pointer to the cell
 */
Cell* world_getCell(float x, float y);

#endif // WORLD_H
```