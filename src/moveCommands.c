#include "moveCommands.h"
#include "IO.h"
#include "config.h"
#include "movement.h"
#include <stdlib.h> // for malloc, free

int moveCommands_init(CommandList **list_ptr)
{
    *list_ptr = malloc(sizeof(CommandList)); // Allocate memory for the list
    if (*list_ptr == NULL) return 1;         // Check if the allocation was successful

    (*list_ptr)->head = NULL; // Initialize the head pointer
    (*list_ptr)->tail = NULL; // Initialize the tail pointer

    return 0; // Return 0 on success
}

int moveCommands_append(CommandList *list, MovementCallback movement, int argument)
{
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

// Helper function to remove the head of the list
void removeHead(CommandList *list, CommandNode *command)
{
    CommandNode *next = command->next; // Save the next pointer
    free(command);                     // Free the memory of the command
    list->head = next;                 // Set the head to the next command
}

int moveCommands_executeAll(CommandList *list)
{
    if (list == NULL) return 1; // Check if the list is initialized

    CommandNode *current = list->head; // Get the head of the list
    if (current == NULL) return 1;     // Check if the list is empty -> return 1 if empty to stop the iteration

    if (current->movement(current->argument)) removeHead(list, current); // Execute the command and remove it if it is finished
    return 0;                                                            // Return 0 if the list is not empty
}