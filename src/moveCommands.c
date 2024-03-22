#include "moveCommands.h"
#include "IO.h"
#include "config.h"
#include "movement.h"
#include <stdlib.h> // for malloc, free

int moveCommands_init(CommandList **list_ptr)
{
    *list_ptr = malloc(sizeof(CommandList));
    if (*list_ptr == NULL)
    {
        return 1;
    }
    (*list_ptr)->head = NULL;
    (*list_ptr)->tail = NULL;
    return 0;
}

int moveCommands_append(CommandList *list, MovementCallback movement, int argument)
{
    CommandNode *newCommand = malloc(sizeof(CommandNode));
    if (newCommand == NULL)
    {
        return 1;
    }
    newCommand->movement = movement;
    newCommand->argument = argument;
    newCommand->next = NULL;
    if (list->head == NULL)
    {
        list->head = newCommand;
        list->tail = newCommand;
    }
    else
    {
        list->tail->next = newCommand;
        list->tail = newCommand;
    }
    return 0;
}

void removeCommand(CommandList *list, CommandNode *command)
{
    CommandNode *next = command->next;
    free(command);
    list->head = next;
}

int moveCommands_executeAll(CommandList *list)
{

    if (list == NULL) return 1;
    CommandNode *current = list->head;
    if (current == NULL) return 1;
    if (current->movement(current->argument)) removeCommand(list, current);
    return 0;
}