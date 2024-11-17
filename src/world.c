#include "world.h"
#include "UART.h"
#include "boot.h"
#include "config/config.h"
#include "state.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// the maze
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
            world_maze[x][y]->distanceToStart = UINT16_MAX;
            world_maze[x][y]->distanceToGoal = UINT16_MAX;
            world_maze[x][y]->posX = x;
            world_maze[x][y]->posY = y;
            world_maze[x][y]->next = NULL;
            world_maze[x][y]->previous = NULL;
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

Direction world_getNextDirection(Cell *cell, bool reachedGoal)
{
    Cell *adjacent[4];
    size_t count = world_getAdjacent(cell, adjacent);

    unsigned int minDistance = UINT16_MAX;
    Cell *minCell = NULL;

    for (int i = 0; i < count; i++)
    {
        Cell *neighbor = adjacent[i];
        if (!reachedGoal && neighbor->distanceToGoal < minDistance)
        {
            minDistance = neighbor->distanceToGoal;
            minCell = neighbor;
        }
        else if (reachedGoal && neighbor->distanceToStart < minDistance)
        {
            minDistance = neighbor->distanceToStart;
            minCell = neighbor;
        }
    }

    if (minCell == NULL)
    {
        // Error: No adjacent cells
        UART_TX1String("Error: No possible move found.\n");
        boot_reset();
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

void world_floodFill(int goalX0, int goalY0, int goalX1, int goalY1, bool goalReached)
{
    Queue queue;       // Create a queue
    initQueue(&queue); // Initialize the queue

    // set all other cells distances to UINT16_MAX
    for (int x = 0; x < MAZE_SIZE; x++)
    {
        for (int y = 0; y < MAZE_SIZE; y++)
        {
            Cell *cell = world_maze[x][y];
            if (cell->posX < goalX0 || cell->posX > goalX1 || cell->posY < goalY0 || cell->posY > goalY1) // If the cell is not in the goal region
            {
                if (goalReached)
                    cell->distanceToStart = UINT16_MAX; // Set the distance to the start to the maximum value
                else
                    cell->distanceToGoal = UINT16_MAX; // Set the distance to the goal to the maximum value

                cell->visited = false; // Set the cell as not visited
            }
            else
            {
                cell->visited = true; // Set the cell as visited
                if (goalReached)
                    cell->distanceToStart = 0; // Set the distance to the start to 0
                else
                    cell->distanceToGoal = 0; // Set the distance to the goal to 0
                enqueue(&queue, cell);        // Add the goal cell to the queue
            }
        }
    }

    while (!isEmpty(&queue))
    {
        Cell *cell = dequeue(&queue);
        int distance = goalReached ? cell->distanceToStart : cell->distanceToGoal;

        Cell *adjacent[4];
        size_t count = world_getAdjacent(cell, adjacent);

        for (size_t i = 0; i < count; i++)
        {
            Cell *neighbor = adjacent[i];
            if (!neighbor->visited)
            {
                if (goalReached)
                    neighbor->distanceToStart = distance + 1;
                else
                    neighbor->distanceToGoal = distance + 1;
                neighbor->visited = true;
                enqueue(&queue, neighbor);
            }
        }
    }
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

void world_resetForDjikstra(){
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        for (int j = 0; j < MAZE_SIZE; j++)
        {
            world_maze[i][j]->distanceToGoal = UINT16_MAX;
            world_maze[i][j]->distanceToStart = UINT16_MAX;
            world_maze[i][j]->visited = false;
            world_maze[i][j]->next = NULL;
            world_maze[i][j]->previous = NULL;

        }
    }
}