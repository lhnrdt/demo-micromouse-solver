#include "moveCommands.h"
#include "movement.h"
#include <stdlib.h> // for malloc, free
#include "UART.h"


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
        UART_TX1String("Error: Memory allocation failed in moveCommands::init\n");
        while (1) {
        }
    }
}

void moveCommands_ensureCapacity(CommandList* list)
{
    if (list->size == list->capacity)
    {
        list->capacity *= 2; // Double the capacity
        list->commands = realloc(list->commands, list->capacity * sizeof(Command));
        if (list->commands == NULL)
        {
            // Memory allocation failed (not enough space on heap)
            UART_TX1String("Error: Memory reallocation failed in moveCommands::ensureCapacity\n");
            while (1) {
            }
        }
    }
}

void moveCommands_append(CommandList* list, MovementCallback movement, int argument)
{
    moveCommands_ensureCapacity(list);
    list->commands[list->size] = (Command){movement, argument};
    list->size++;
}

int moveCommands_executeAll(CommandList* list)
{
    static int currentCommand = 0;
    if (currentCommand < list->size)
    {
        currentCommand += list->commands[currentCommand].movement(list->commands[currentCommand].argument);
        return 0;
    }
    currentCommand = 0;
    moveCommands_free(list);
        return 1;
}

void moveCommands_free(CommandList* list)
{
    free(list->commands);
    list->commands = NULL;
    list->size = 0;
    list->capacity = 0;
}