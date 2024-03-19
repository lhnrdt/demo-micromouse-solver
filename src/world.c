#include "world.h"
#include "config.h"
#include <stdint.h>
#include <stdlib.h>

static Cell *world[MAZE_SIZE][MAZE_SIZE];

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
        while (1) {}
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
 * @return Cell The cell that was removed
 */
Cell *dequeue(Queue *queue)
{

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

world_init(void)
{
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        for (int j = 0; j < MAZE_SIZE; j++)
        {
            world[i][j] = malloc(sizeof(Cell));
            world[i][j]->north = false;
            world[i][j]->east = false;
            world[i][j]->south = false;
            world[i][j]->west = false;
            world[i][j]->visited = false;
            world[i][j]->distance = UINT16_MAX;
            world[i][j]->posX = i;
            world[i][j]->posY = j;
        }
    }
}

Cell *world_getCell(float xmm, float ymm)
{
    int x = (int)(xmm / MAZE_CELL_SIZE);
    int y = (int)(ymm / MAZE_CELL_SIZE);
    return world[x][y];
}

void *world_getAdjacent(Cell *(*world)[MAZE_SIZE], Cell *cell, Cell **adjacent)
{
    int x = cell->posX;
    int y = cell->posY;

    if (x > 0 && !cell->north)
    {
        adjacent[0] = &world[x - 1][y]; // North
    }
    if (y < MAZE_SIZE - 1 && !cell->east)
    {
        adjacent[1] = &world[x][y + 1]; // East
    }
    if (x < MAZE_SIZE - 1 && !cell->south)
    {
        adjacent[2] = &world[x + 1][y]; // South
    }
    if (y > 0 && !cell->west)
    {
        adjacent[3] = &world[x][y - 1]; // West
    }

    return adjacent;
}

void world_floodFill(Cell *(*world)[MAZE_SIZE], int goalX, int goalY)
{
    Queue queue;                      // Create a queue
    initQueue(&queue);                // Initialize the queue
    Cell *goal = world[goalX][goalY]; // Get the goal cell
    goal->distance = 0;               // Set the distance to 0
    goal->visited = true;             // Mark the goal cell as visited
    enqueue(&queue, goal);            // Add the goal cell to the queue

    while (isEmpty(&queue))
    {
        Cell *cell = dequeue(&queue);
        int distance = cell->distance;

        Cell *adjacent[4];
        world_getAdjacent(world, cell, adjacent);

        for (int i = 0; i < 4; i++)
        {
            Cell *neighbor = adjacent[i];
            if (neighbor != NULL && !neighbor->visited)
            {
                neighbor->distance = distance + 1;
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
            free(world[i][j]);
        }
    }
}