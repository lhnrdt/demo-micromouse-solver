#include "protocol.h"
#include <stdlib.h> // for malloc, free

void protocol_init(Protocol *protocol)
{
    if (protocol->commands != NULL)
    {
        free(protocol->commands);
    }

    protocol->size = 0;
    protocol->capacity = 1;

    protocol->commands = malloc(protocol->capacity * sizeof(Command));

    if (protocol->commands == NULL)
    {
        while (1) {}
    }
}

void protocol_ensureCapacity(Protocol *protocol)
{
    if (protocol->size == protocol->capacity)
    {
        protocol->capacity *= 2;
        protocol->commands = realloc(protocol->commands, protocol->capacity * sizeof(Command));
    }
}

void protocol_registerCommand(Protocol *protocol, Command command)
{
    protocol_ensureCapacity(protocol);
    protocol->commands[protocol->size] = command;
    protocol->size++;
}

void protocol_parseRXBuffer(Protocol *protocol, char *buffer, size_t length)
{

}

void protocol_free(Protocol *protocol)
{
    free(protocol->commands);
    protocol->size = 0;
    protocol->capacity = 0;
}