#ifndef PATH_H
#define PATH_H

#include "world.h"
typedef struct Path
{
    Cell *head;
} Path;

void path_init(Path** path);

bool path_findBestPath(Path *path);

#endif // PATH_H