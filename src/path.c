#include "path.h"
#include "UART.h"
#include "boot.h"
#include "world.h"

#include <stdio.h>
#include <stdlib.h>

Path *path_create()
{
    Path *newPath = (Path *)malloc(sizeof(Path));
    if (newPath == NULL)
    {
        UART_TX1String("Error: Could not allocate memory for path\n");
        //boot_reset(); 
while(1){};
    }
    newPath->front = NULL;
    newPath->rear = NULL;
    newPath->size = 0;
    return newPath;
}

void path_push(Path **path, Cell *cell)
{
    char str[64];
    sprintf(str, "Pushing cell (%d, %d)\n", cell->posX, cell->posY);
    UART_TX1String(str);
    PathNode *newNode = (PathNode *)malloc(sizeof(PathNode));
    if (newNode == NULL)
    {
        UART_TX1String("Error: Could not allocate memory for path node\n");
        //boot_reset(); 
while(1){};
    }
    newNode->cell = cell;
    newNode->next = NULL;
    newNode->prev = NULL;
    if ((*path)->front == NULL)
    {
        (*path)->front = newNode;
        (*path)->rear = newNode;
    }
    else
    {
        newNode->next = (*path)->front;
        (*path)->front->prev = newNode;
        (*path)->front = newNode;
    }
    (*path)->size++;
}

void path_pushOrPopIfSame(Path **path, Cell *cell)
{
    if ((*path)->front == NULL)
    {
        path_push(path, cell);
        return;
    }
    if ((*path)->front->cell == cell)
    {
        path_pop(path);
        return;
    }
    path_push(path, cell);
}

Cell *path_pop(Path **path)
{
    char str[64];
    sprintf(str, "Popping cell (%d, %d)\n", (*path)->front->cell->posX, (*path)->front->cell->posY);
    UART_TX1String(str);
    if (*path == NULL)
    {
        UART_TX1String("Error: Tried to pop from empty path\n");
        //boot_reset(); 
while(1){};
    }
    PathNode *node = (*path)->front;
    Cell *cell = node->cell;
    if ((*path)->front == (*path)->rear)
    {
        (*path)->front = NULL;
        (*path)->rear = NULL;
    }
    else
    {
        (*path)->front = node->next;
        (*path)->front->prev = NULL;
    }
    free(node);
    (*path)->size--;
    return cell;
}

Cell *path_peek(Path *path)
{
    if (path == NULL)
    {
        UART_TX1String("Error: Tried to peek at empty path\n");
        //boot_reset(); 
while(1){};
    }
    return path->front->cell;
}