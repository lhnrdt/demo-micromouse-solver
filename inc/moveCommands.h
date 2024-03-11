#ifndef MOVECOMMANDS_H
#define MOVECOMMANDS_H
#include <stddef.h>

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


void moveCommand_init(CommandList* list);

void moveCommand_append(CommandList* list, int commandType, int value);

void moveCommand_free(CommandList* list);

void moveCommand_executeAll(CommandList* list);


#endif // MOVECOMMANDS_H