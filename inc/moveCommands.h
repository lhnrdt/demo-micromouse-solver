#ifndef MOVECOMMANDS_H
#define MOVECOMMANDS_H
#include <stddef.h>

#define MOVE_FORWARD_DISTANCE(X) &movement_forwardUntilDistance, X
#define MOVE_FORWARD_WALL &movement_forwardUntilSpacing, 999
#define MOVE_FORWARD_SPACINGS_LEFT(X) &movement_forwardUntilSpacing, -X
#define MOVE_FORWARD_SPACINGS_RIGHT(X) &movement_forwardUntilSpacing, X
#define MOVE_FORWARD_TO_JUNCTION &movement_forwardUntilSpacing, 0
#define TURN_LEFT &movement_TurnClockwise, -90
#define TURN_RIGHT &movement_TurnClockwise, 90
#define TURN_AROUND &movement_TurnClockwise, 180
#define WAIT_MS(X) &movement_waitInMS, X

typedef int (*MovementCallback)(int);

/**
 * @brief CommandNode struct
 */
typedef struct CommandNode
{
    MovementCallback movement; // Function pointer to the movement function
    int argument;              // Argument to the movement function
    struct CommandNode *next;  // Pointer to the next command
} CommandNode;

/**
 * @brief CommandList struct
 */
typedef struct
{
    CommandNode *head; // Pointer to the first command
    CommandNode *tail; // Pointer to the last command
} CommandList;

/**
 * @brief Initialize a CommandList
 * @param list_ptr Pointer to the CommandList pointer
 * @return 0 on success, 1 on failure
 */
int moveCommands_init(CommandList **list);

/**
 * @brief Append a command to the CommandList
 * @param list Pointer to the CommandList
 * @param movement Function pointer to the movement function
 * @param argument Argument to the movement function
 * @return 0 on success, 1 on failure
 */
int moveCommands_append(CommandList *list, MovementCallback movement, int argument);

/**
 * @brief Executes the command list and removes the executed commands
 * @param list Pointer to the CommandList
 * @return 0 if unfinished, 1 if finished
 *
 */
int moveCommands_executeAll(CommandList *list);

#endif // MOVECOMMANDS_H