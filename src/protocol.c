#include "protocol.h"
#include "UART.h"
#include "config/config.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h> // for malloc, free
#include <string.h>

typedef struct
{
    const char *name;
    ProtocolFunction execute;
    struct ProtocolNode *next;

} ProtocolNode;

typedef struct
{
    ProtocolNode *buckets[PROTOCOL_HASH_TABLE_SIZE];
} ProtocolHashTable;

static ProtocolHashTable protocol;

/**
 * Hash function for the protocol handler.
 */
size_t hash(const char *key)
{
    unsigned long value = 0;
    size_t keyLen = strlen(key);

    // hash the string
    for (size_t i = 0; i < keyLen; ++i)
    {
        value = value * 37 + key[i];
    }
    return value % PROTOCOL_HASH_TABLE_SIZE;
}

void protocol_registerCommand(const char *name, ProtocolFunction execute)
{
    size_t bucket = hash(name);
    ProtocolNode *newNode = (ProtocolNode *)malloc(sizeof(ProtocolNode));
    newNode->name = strdup(name);
    newNode->execute = execute;
    newNode->next = protocol.buckets[bucket];
    protocol.buckets[bucket] = newNode;
}

ProtocolFunction protocol_lookup(const char *name)
{
    size_t bucket = hash(name);
    ProtocolNode *node = protocol.buckets[bucket];
    while (node != NULL)
    {
        if (strcmp(node->name, name) == 0)
        {
            return node->execute;
        }
        node = node->next;  
    }
    return NULL; // not found
}

void protocol_init()
{
    for (size_t i = 0; i < PROTOCOL_HASH_TABLE_SIZE; i++)
    {
        protocol.buckets[i] = NULL;
    }
}

// example of a command: "set 1 2 3"
void protocol_executeCommand(char *command)
{
    char response[64];
    char *argv[PROTOCOL_MAX_ARGC];
    int argc = 0;
    char *token = strtok(command, " ");
    while (token != NULL)
    {
        argv[argc++] = token;
        token = strtok(NULL, " ");
    }

    ProtocolFunction execute = protocol_lookup(argv[0]);
    if (execute != NULL)
    {
        execute(argc, argv);

        // echo the command and arguments
        sprintf(response, "Success: %s", argv[0]);
        for (int i = 1; i < argc; i++)
        {
            strcat(response, " ");
            strcat(response, argv[i]);
        }
        strcat(response, "\n");

        UART_TX1String(response);
    }
    else
    {
        sprintf(response, "Command not found: %s\n", argv[0]);
        UART_TX1String(response);
    }
}