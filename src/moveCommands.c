#include "moveCommands.h"
#include "IO.h"
#include "UART.h"
#include "boot.h"
#include "config/config.h"
#include "movement.h"
#include <stdlib.h> // for malloc, free

int moveCommands_init(CommandList **list_ptr)
{
    *list_ptr = malloc(sizeof(CommandList)); // Allocate memory for the list
    if (*list_ptr == NULL)
    {
        UART_TX1String("Error: Memory allocation failed in moveCommands::init\n");
        boot_reset();
        return 1; // Check if the allocation was successful
    }

    (*list_ptr)->head = NULL; // Initialize the head pointer
    (*list_ptr)->tail = NULL; // Initialize the tail pointer

    return 0; // Return 0 on success
}

int moveCommands_append(CommandList *list, MovementCallback movement, int argument)
{
    IO_LED1 = LEDOFF;
    CommandNode *newCommand = malloc(sizeof(CommandNode)); // Allocate memory for the new command
    if (newCommand == NULL) return 1;                      // Check if the allocation was successful

    newCommand->movement = movement; // Set the movement function
    newCommand->argument = argument; // Set the argument
    newCommand->next = NULL;         // Set the next pointer to NULL

    if (list->head == NULL)
    {                            // If the list is empty
        list->head = newCommand; // Set the head to the new command
        list->tail = newCommand; // Set the tail to the new command
    }
    else
    {                                  // If the list is not empty
        list->tail->next = newCommand; // Set the next pointer of the current tail to the new command
        list->tail = newCommand;       // Set the tail to the new command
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