/*
 * File:   callbackList.h
 * Author: proto
 *
 * Created on February 17, 2024, 3:30 PM
 */

#ifndef CALLBACKLIST_H
#define CALLBACKLIST_H

#include <stddef.h>

#include "timers.h"

typedef struct CallbackNode
{
    TimerCallback callback;    // Dynamic array of callbacks
    struct CallbackNode *next; // Pointer to the next callback
    struct CallbackNode *prev; // Pointer to the previous callback
} CallbackNode;

typedef struct
{
    CallbackNode *head; // Pointer to the first callback
    CallbackNode *tail; // Pointer to the last callback
} CallbackList;

/**
 * Initializes a CallbackList
 */
int callbackList_init(CallbackList **list_ptr);

/**
 * Appends a callback to the list
 */
int callbackList_append(CallbackList *list, TimerCallback callback);

/**
 * Executes all callbacks in the list
 * @return 1 if the stop flag was set by any callback, 0 otherwise
 */
int callbackList_executeAll(CallbackList *list);

#endif /* CALLBACKLIST_H */
