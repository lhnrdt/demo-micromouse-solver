#include "protocol.h"
#include "config.h"

#include <stdlib.h> // for malloc, free

static Protocol protocol;

void protocol_init()
{
    if (protocol.commands != NULL)
    {
        free(protocol.commands);
    }

    protocol.size = 0;
    protocol.capacity = 1;

    protocol.commands = malloc(protocol.capacity * sizeof(Command));

    if (protocol.commands == NULL)
    {
        while (1) {}
    }
}

void protocol_ensureCapacity()
{
    if (protocol.size == protocol.capacity)
    {
        protocol.capacity *= 2;
        protocol.commands = realloc(protocol.commands, protocol.capacity * sizeof(Command));
    }
}

void protocol_registerCommand(Command *command)
{
    protocol_ensureCapacity(protocol);
    protocol.commands[protocol.size] = command;
    protocol.size++;
}

void protocol_processCommand(char *command)
{
    IO_LED_BACK = !IO_LED_BACK;
}

void protocol_free()
{
    free(protocol.commands);
    protocol.size = 0;
    protocol.capacity = 0;
}