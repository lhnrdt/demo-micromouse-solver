#include "moveCommands.h"
#include "movement.h"
#include <stdlib.h> // for malloc, free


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

void moveCommands_ensureCapacity(CommandList* list)
{
    if (list->size == list->capacity)
    {
        list->capacity *= 2; // Double the capacity
        list->commands = realloc(list->commands, list->capacity * sizeof(Command));
    }
}

void moveCommands_append(CommandList* list, int commandType, float argument_1, int argument_2, int argument_3)
{
    moveCommands_ensureCapacity(list);
    list->commands[list->size] = (Command){commandType, argument_1, argument_2, argument_3};
    list->size++;
}

int moveCommands_executeAll(CommandList* list)
{
    static int currentCommand = 0;
    if (currentCommand < list->size)
    {
        switch (list->commands[currentCommand].commandType)
        {
        case MOVE_FORWARD:
            currentCommand += movement_forwardUntilSpacing(list->commands[currentCommand].argument_1, list->commands[currentCommand].argument_2, list->commands[currentCommand].argument_3);
            return 0;
        case TURN:
            currentCommand += movement_TurnClockwise(list->commands[currentCommand].argument_1);
            return 0;
        case WAIT:
            currentCommand += movement_waitInMS(list->commands[currentCommand].argument_1);
            return 0;
        }
    }
    currentCommand = 0;
    return 1;
}

void moveCommands_free(CommandList* list)
{
    free(list->commands);
    list->commands = NULL;
    list->size = 0;
    list->capacity = 0;
}