#include "moveCommands.h"
#include "movement.h"

#define FORWARD 0
#define TURN 1



void moveCommands_init(CommandList* list){
    if (list->commands != NULL)
    {
        free(list->commands);
    }
    list->size = 0;
    list->capacity = 1; // Start with some initial capacity

    list->commands = malloc(list->capacity * sizeof(Command));

    if (list->commands == NULL)
    {
        // Memory allocation failed (not enough space on heap)
        while (1) {}
    }
}

void callbackList_ensureCapacity(CommandList* list)
{
    if (list->size == list->capacity)
    {
        list->capacity *= 2; // Double the capacity
        list->commands = realloc(list->commands, list->capacity * sizeof(Command));
    }
}

void moveCommands_append(CommandList* list, int commandType, int value)
{
    callbackList_ensureCapacity(list);
    list->commands[list->size] = (Command){commandType, value};
    list->size++;
}

int moveCommands_executeAll(CommandList* list)
{
    static int currentCommand = 0;
    if (currentCommand < list->size)
    {
        switch (list->commands[currentCommand].commandType)
        {
        case FORWARD:
            currentCommand += movement_forwardUntilSpacing(list->commands[currentCommand].argument_1, list->commands[currentCommand].argument_2, list->commands[currentCommand].argument_3);
            break;
        case TURN:
            currentCommand += movement_TurnClockwise(list->commands[currentCommand].argument_1);
            break;
        }
        return 0;
    }
    currentCommand = 0;
    return 1;
}

void callbackList_free(CommandList* list)
{
    free(list->commands);
    list->commands = NULL;
    list->size = 0;
    list->capacity = 0;
}