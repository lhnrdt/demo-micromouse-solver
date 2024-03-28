#ifndef PATH_H
#define PATH_H

#include "world.h"

typedef struct
{
    Cell *cell;
    struct PathNode *next;
    struct PathNode *prev;
} PathNode;

typedef struct
{
    PathNode *front;
    PathNode *rear;
    int size;
} Path;

Path *path_create();
void path_push(Path **path, Cell *cell);
void path_pushOrPopIfSame(Path **path, Cell *cell);
Cell *path_pop(Path **path);
Cell *path_peek(Path *path);

#endif // PATH_H