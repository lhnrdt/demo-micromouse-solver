#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stddef.h>

#define PROTOCOL_MAX_COMMAND_SIZE 16
#define PROTOCOL_MAX_ARGS 4

typedef int (*ProtocolCommandHandler)(int *args); // Function pointer to a command handler

/**
 * @brief Command struct
 */
typedef struct
{
    char command[PROTOCOL_MAX_COMMAND_SIZE];
    char args[PROTOCOL_MAX_ARGS];
    ProtocolCommandHandler handler;
} Command;

/**
 * @brief Protocol struct
 */
typedef struct
{
    Command *commands;
    size_t size;
    size_t capacity;
} Protocol;

void protocol_init(Protocol *protocol);

void protocol_registerCommand(Protocol *protocol, Command *command);

void protocol_parseRXBuffer(Protocol *protocol, char *buffer, size_t size);

void protocol_free(Protocol *protocol);



#endif