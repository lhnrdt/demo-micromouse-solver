#ifndef MOVECOMMANDS_H
#define MOVECOMMANDS_H
#include <stddef.h>

#define MOVE_FORWARD_DISTANCE(X) &movement_forwardUntilDistance, X
#define MOVE_FORWARD_WALL &movement_forwardUntilSpacing, 0
#define MOVE_FORWARD_SPACINGS_LEFT(X) &movement_forwardUntilSpacing, -X
#define MOVE_FORWARD_SPACINGS_RIGHT(X) &movement_forwardUntilSpacing, X
#define TURN_LEFT &movement_TurnClockwise, -90
#define TURN_RIGHT &movement_TurnClockwise, 90
#define TURN_AROUND &movement_TurnClockwise, 180
#define WAIT_MS(X) &movement_waitInMS, X

typedef int (*MovementCallback)(int);

typedef struct CommandNode{
    MovementCallback movement;
    int argument;
    struct CommandNode* next;
} CommandNode;

typedef struct {
    CommandNode* head;
    CommandNode* tail;
} CommandList;


int moveCommands_init(CommandList** list);

int moveCommands_append(CommandList* list, MovementCallback movement, int argument);

int moveCommands_executeAll(CommandList* list);


#endif // MOVECOMMANDS_H