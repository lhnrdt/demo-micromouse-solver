#include "world.h"
#include "UART.h"
#include "config.h"
#include "state.h"
#include "stdlib.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

Cell *world_maze[MAZE_SIZE][MAZE_SIZE];

/**
 * @brief A node in the queue
 */
typedef struct CellQueueNode
{
    Cell *cell;
    struct CellQueueNode *next;
} CellQueueNode;

/**
 * @brief A queue of cells
 */
typedef struct
{
    CellQueueNode *front;
    CellQueueNode *rear;
    int size;
} Queue;

/**
 * @brief Initialize the queue
 *
 * @param queue The queue to initialize
 */
void initQueue(Queue *queue)
{
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/**
 * @brief Check if the queue is empty
 *
 * @param queue The queue to check
 * @return true If the queue is empty
 * @return false If the queue is not empty
 */
bool isEmpty(Queue *queue)
{
    return queue->size == 0;
}

/**
 * @brief Add a cell to the queue
 *
 * @param queue The queue to add to
 * @param cell The cell to add
 */
void enqueue(Queue *queue, Cell *cell)
{
    CellQueueNode *newNode = malloc(sizeof(CellQueueNode));

    if (newNode == NULL)
    {
        // Error allocating memory
        UART_TX1String("Error: Memory allocation failed in world::enqueue\n");
        while (1)
        {
        }
    }

    newNode->cell = cell;
    newNode->next = NULL;

    // If the queue is empty
    if (queue->rear == NULL)
    {
        queue->front = newNode;
    }
    else // If the queue is not empty
    {
        queue->rear->next = newNode;
    }

    // Update the rear of the queue
    queue->rear = newNode;
    queue->size++;
}

/**
 * @brief Remove a cell from the queue
 *
 * @param queue The queue to remove from
 * @return Cell The cell pointer that was removed
 */
Cell *dequeue(Queue *queue)
{
    if (isEmpty(queue))
    {
        // Error: Queue is empty
        UART_TX1String("Error: Queue is empty in world::dequeue\n");
        while (1)
        {
        }
    }

    CellQueueNode *temp = queue->front;
    Cell *cell = temp->cell;

    queue->front = queue->front->next;
    if (queue->front == NULL)
    {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;

    return cell;
}

void world_init(void)
{
    for (int y = 0; y < MAZE_SIZE; y++)
    {
        for (int x = 0; x < MAZE_SIZE; x++)
        {
            world_maze[x][y] = malloc(sizeof(Cell));

            if (world_maze[x][y] == NULL)
            {
                // Error allocating memory
                UART_TX1String("Error: Memory allocation failed in world::init\n");
                while (1)
                {
                }
            }

            world_maze[x][y]->north = x == 0;
            world_maze[x][y]->east = y == MAZE_SIZE - 1;
            world_maze[x][y]->south = x == MAZE_SIZE - 1;
            world_maze[x][y]->west = y == 0;
            world_maze[x][y]->explored = false;
            world_maze[x][y]->visited = false;
            world_maze[x][y]->distance = UINT16_MAX;
            world_maze[x][y]->posX = x;
            world_maze[x][y]->posY = y;
        }
    }
}

Cell *world_getCell(float xmm, float ymm)
{
    int x = (int)((xmm + 0.5 * MAZE_CELL_SIZE) / MAZE_CELL_SIZE);
    int y = (int)((ymm + 0.5 * MAZE_CELL_SIZE) / MAZE_CELL_SIZE);
    return world_maze[x][y];
}

void world_setWalls(int x, int y, bool north, bool east, bool south, bool west)
{
    world_maze[x][y]->north = (world_maze[x][y]->north || north);
    if (x > 0)
    {
        world_maze[x - 1][y]->south = world_maze[x][y]->north;
    }

    world_maze[x][y]->east = (world_maze[x][y]->east || east);
    if (y < MAZE_SIZE - 1)
    {
        world_maze[x][y + 1]->west = world_maze[x][y]->east;
    }

    world_maze[x][y]->south = (world_maze[x][y]->south || south);
    if (x < MAZE_SIZE - 1)
    {
        world_maze[x + 1][y]->north = world_maze[x][y]->south;
    }

    world_maze[x][y]->west = (world_maze[x][y]->west || west);
    if (y > 0)
    {
        world_maze[x][y - 1]->east = world_maze[x][y]->west;
    }
}

void world_updateWalls(Cell *cell, Direction direction, bool left, bool front, bool right)
{
    int x = cell->posX;
    int y = cell->posY;

    switch (direction)
    {
    case NORTH:
        world_setWalls(x, y, front, right, false, left);
        break;
    case EAST:
        world_setWalls(x, y, left, front, right, false);
        break;
    case SOUTH:
        world_setWalls(x, y, false, left, front, right);
        break;
    case WEST:
        world_setWalls(x, y, right, false, left, front);
        break;
    }
}

bool world_contains(unsigned int x, unsigned int y)
{
    return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE;
}

size_t world_getAdjacent(Cell *cell, Cell *adjacent[4])
{
    size_t count = 0;
    int x = cell->posX;
    int y = cell->posY;

    if (x > 0 && !cell->north)
    {
        adjacent[count++] = world_maze[x - 1][y]; // North
            }
    if (y < MAZE_SIZE - 1 && !cell->east)
    {
        adjacent[count++] = world_maze[x][y + 1]; // East
            }
    if (x < MAZE_SIZE - 1 && !cell->south)
    {
        adjacent[count++] = world_maze[x + 1][y]; // South
            }
    if (y > 0 && !cell->west)
    {
        adjacent[count++] = world_maze[x][y - 1]; // West
            }

    return count;
}

Direction world_getNextDirection(Cell *cell)
{
    Cell *adjacent[4];
    size_t count = world_getAdjacent(cell, adjacent);

    unsigned int minDistance = UINT16_MAX;
    Cell *minCell = NULL;

    for (int i = 0; i < count; i++)
    {
        Cell *neighbor = adjacent[i];
        if (neighbor->distance < minDistance)
        {
            minDistance = neighbor->distance;
            minCell = neighbor;
        }
    }
    if (minCell->posX == cell->posX - 1)
    {
        return NORTH;
    }
    else if (minCell->posY == cell->posY + 1)
    {
        return EAST;
    }
    else if (minCell->posX == cell->posX + 1)
    {
        return SOUTH;
    }
    else
    {
        return WEST;
    }
}

void world_floodFill(int goalX, int goalY)
{
    Queue queue;                           // Create a queue
    initQueue(&queue);                     // Initialize the queue
    Cell *goal = world_maze[goalX][goalY]; // Get the goal cell
    goal->distance = 0;                    // Set the distance to 0
    goal->visited = true;                  // Mark the goal cell as visited

    // set all other cells distances to UINT16_MAX
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        for (int j = 0; j < MAZE_SIZE; j++)
        {
            if (world_maze[i][j] != goal)
            {
                world_maze[i][j]->distance = UINT16_MAX;
                world_maze[i][j]->visited = false;
            }
        }
    }
    enqueue(&queue, goal); // Add the goal cell to the queue

    while (!isEmpty(&queue))
    {
                Cell *cell = dequeue(&queue);
                int distance = cell->distance;

        Cell *adjacent[4];
        size_t count = world_getAdjacent(cell, adjacent);
        
        char buffer[100];
        sprintf(buffer, "Count: %d\n", count);
        UART_TX1String(buffer);

        sprintf(buffer, "CellX: %d, CellY: %d\n", cell->posX, cell->posY);
        UART_TX1String(buffer);

        for (size_t i = 0; i < count; i++)
        {
            Cell *neighbor = adjacent[i];
            if (neighbor == NULL)
            {
                sprintf(buffer, "Neighbor at cell %d, %d is NULL\n", cell->posX, cell->posY);
                UART_TX1String(buffer);
                UART_TX1World(world_maze, cell->posX, cell->posY, NORTH);
            }

            if (!neighbor->visited)
            {
                neighbor->distance = distance + 1;
                neighbor->visited = true;
                                enqueue(&queue, neighbor);
            }
        }
    }

    // UART_TX1String("End i-th Loop\n");
        }
    }

    // sprintf(buffer, "Flood Fill Done\n");
}

void world_destroy(void)
{
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        for (int j = 0; j < MAZE_SIZE; j++)
        {
            free(world_maze[i][j]);
        }
    }
}