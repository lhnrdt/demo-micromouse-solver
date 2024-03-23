#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stddef.h>

typedef void (*ProtocolFunction)(int argc, char *argv[]);

void protocol_registerCommand(const char *name, ProtocolFunction *execute);
void protocol_executeCommand(char *command);
void protocol_init();

#endif