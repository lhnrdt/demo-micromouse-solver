/*
 * File:   DynamicCallbackList.h
 * Author: proto
 *
 * Created on February 17, 2024, 3:30 PM
 */

#ifndef DYNAMICCALLBACKLIST_H
#define DYNAMICCALLBACKLIST_H

#include <stddef.h>

#include "timers.h"

typedef struct TimerCallbackList
{
    TimerCallback *callbacks; // Dynamic array of callbacks
    size_t size;              // Number of registered callbacks
    size_t capacity;          // Current capacity of the array
} TimerCallbackList;

/**
 * Initializes a TimerCallbackList
 */
void CallbackList_init(TimerCallbackList *list);

/**
 * Appends a callback to the list
 */
void dynamicCallbacklist_append(TimerCallbackList *list, TimerCallback callback);

/**
 * Executes all callbacks in the list
 * @return 1 if the stop flag was set by any callback, 0 otherwise
 */
int dynamicCallbacklist_executeAll(TimerCallbackList *list);

/**
 * Frees the memory of the list
 */
void dynamicCallbacklist_free(TimerCallbackList *list);

#endif /* DYNAMICCALLBACKLIST_H */
