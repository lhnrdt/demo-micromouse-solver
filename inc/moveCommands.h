#ifndef MOVECOMMANDS_H
#define MOVECOMMANDS_H
#include <stddef.h>

#define MOVE_FORWARD 0
#define TURN 1
#define WAIT 2

typedef struct {
    int commandType;
    float argument_1;
    int argument_2;
    int argument_3;
} Command;

typedef struct {
    Command* commands;
    size_t size;
    size_t capacity;
} CommandList;


void moveCommands_init(CommandList* list);

void moveCommands_append(CommandList* list, int commandType, float argument_1, int argument_2, int argument_3);

void moveCommands_free(CommandList* list);

int moveCommands_executeAll(CommandList* list);


#endif // MOVECOMMANDS_H