#include "path.h"
#include "UART.h"
#include "boot.h"
#include "world.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct PathQueueNode
{
    Cell *cell;
    struct PathQueueNode *next;
    struct PathQueueNode *previous;
} PathQueueNode;

typedef struct PathQueue
{
    PathQueueNode *head;
    PathQueueNode *tail;
    int size;
} PathQueue;

void path_initQueue(PathQueue **queue)
{
    *queue = malloc(sizeof(PathQueue));
    if (*queue == NULL)
    {
        UART_TX1String("Error: Memory allocation failed in path::initQueue\n");
        boot_reset();
    }
    (*queue)->head = NULL;
    (*queue)->tail = NULL;
    (*queue)->size = 0;
}

bool path_isEmpty(PathQueue *queue)
{
    return queue->size == 0;
}

void path_enqueue(PathQueue *queue, Cell *cell)
{
    PathQueueNode *newQueueNode = (PathQueueNode *)malloc(sizeof(PathQueueNode));
    newQueueNode->cell = cell;
    newQueueNode->next = NULL;
    newQueueNode->previous = NULL;

    if (path_isEmpty(queue))
    {
        queue->head = newQueueNode;
        queue->tail = newQueueNode;
    }
    else
    {
        queue->tail->next = newQueueNode;
        newQueueNode->previous = queue->tail;
        queue->tail = newQueueNode;
    }
    queue->size++;
}

PathQueueNode *path_getSmallestDistance(PathQueue *queue)
{
    PathQueueNode *current = queue->head;
    PathQueueNode *smallest = current;
    while (current != NULL)
    {
        if (current->cell->distanceToStart < smallest->cell->distanceToStart)
        {
            smallest = current;
        }
        current = current->next;
    }
    return smallest;
}

void path_removeQueueNode(PathQueue *queue, PathQueueNode *node)
{
    if (node->previous != NULL)
    {
        node->previous->next = node->next;
    }
    if (node->next != NULL)
    {
        node->next->previous = node->previous;
    }
    if (queue->head == node)
    {
        queue->head = node->next;
    }
    if (queue->tail == node)
    {
        queue->tail = node->previous;
    }
    free(node);
    queue->size--;
}

void path_destroyQueue(PathQueue *queue)
{
    while (!path_isEmpty(queue))
    {
        PathQueueNode *current = queue->head;
        queue->head = current->next;
        queue->size--;
        free(current);
    }
    free(queue);
}

bool path_isGoal(Cell *cell)
{
    int x = cell->posX;
    int y = cell->posY;

    if (x == MAZE_GOAL_X0 || x == MAZE_GOAL_X1)
    {
        if (y == MAZE_GOAL_Y0 || y == MAZE_GOAL_Y1)
        {
            return true;
        }
    }
    return false;
}

void path_addNeighborsToQueue(PathQueue *queue, Cell *currentCell)
{
    int x = currentCell->posX;
    int y = currentCell->posY;

    if (x > 0 && !currentCell->north)
    {

        Cell *north = world_maze[x - 1][y];

        if (north->explored && !north->visited)
        {
            if (north->previous == NULL)
            {
                north->previous = currentCell;
                path_enqueue(queue, north);
            }

            if (currentCell->distanceToStart + 1 < north->distanceToStart)
            {
                north->previous = currentCell;
                north->distanceToStart = currentCell->distanceToStart + 1;
            }
        }
    }
    if (y < MAZE_SIZE - 1 && !currentCell->east)
    {

        Cell *east = world_maze[x][y + 1];

        if (east->explored && !east->visited)
        {
            if (east->previous == NULL)
            {
                east->previous = currentCell;
                path_enqueue(queue, east);
            }

            if (currentCell->distanceToStart + 1 < east->distanceToStart)
            {
                east->previous = currentCell;
                east->distanceToStart = currentCell->distanceToStart + 1;
            }
        }
    }
    if (x < MAZE_SIZE - 1 && !currentCell->south)
    {

        Cell *south = world_maze[x + 1][y];
        
        if (south->explored && !south->visited)
        {
            if (south->previous == NULL)
            {
                south->previous = currentCell;
                path_enqueue(queue, south);
            }

            if (currentCell->distanceToStart + 1 < south->distanceToStart)
            {
                south->previous = currentCell;
                south->distanceToStart = currentCell->distanceToStart + 1;
            }
        }
    }
    if (y > 0 && !currentCell->west)
    {

        Cell *west = world_maze[x][y - 1];

        if (west->explored && !west->visited)
        {
            if (west->previous == NULL)
            {
                west->previous = currentCell;
                path_enqueue(queue, west);
            }

            if (currentCell->distanceToStart + 1 < west->distanceToStart)
            {
                west->previous = currentCell;
                west->distanceToStart = currentCell->distanceToStart + 1;
            }
        }
    }
}

void path_init(Path **path)
{
    *path = malloc(sizeof(Path));
    if (*path == NULL)
    {
        UART_TX1String("Error: Memory allocation failed in path::init\n");
        boot_reset();
    }
    (*path)->head = NULL;
}

bool path_findBestPath(Path *path)
{

    world_resetForDjikstra();
    char stringBuffer[256];

    PathQueue *queue;
    path_initQueue(&queue);

    Cell *start = world_getCell(MAZE_START_X, MAZE_START_Y);
    start->distanceToStart = 0;

    path_enqueue(queue, start);

    while (!path_isEmpty(queue))
    {
        PathQueueNode *currentQueueNode = path_getSmallestDistance(queue);
        Cell *currentCell = currentQueueNode->cell;

        if (path_isGoal(currentCell))
        {
            path->head = currentQueueNode->cell;
            UART_TX1String("Goal found\n");
            break;
        }

        path_addNeighborsToQueue(queue, currentCell);

        UART_TX1World(world_maze, -1, -1, MAZE_START_DIR, false);
        currentCell->visited = true;
        path_removeQueueNode(queue, currentQueueNode);
    }

    path_destroyQueue(queue);


    if (path->head == NULL)
    {
        return false;
    }

    Cell* currentCell = path->head;
    
    while (currentCell->previous != NULL)
    {
        currentCell->previous->next = currentCell;
        currentCell = currentCell->previous;
    }

    path->head = currentCell;

    UART_TX1String("Path: \n");
    Cell *current = path->head;
    while (current->next != NULL)
    {
        sprintf(stringBuffer, "(%d, %d)->", current->posX, current->posY);
        UART_TX1String(stringBuffer);
        current = current->next;
    }
    UART_TX1String("GOAL \n");

    return true;
}