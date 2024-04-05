#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stddef.h>

// function te
typedef void (*ProtocolFunction)(int argc, char *argv[]);

/**
 * Registers a command with the protocol handler.
 */
void protocol_registerCommand(const char *name, ProtocolFunction execute);

/**
 * Looks up a command in the protocol handler.
 */
void protocol_executeCommand(char *command);

/**
 * Initializes the protocol handler.
 */
void protocol_init();

#endif