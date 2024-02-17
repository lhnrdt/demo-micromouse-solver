/*
 * File:   callbackList.h
 * Author: proto
 *
 * Created on February 17, 2024, 3:30 PM
 */

#ifndef DYNAMICcallbackList_H
#define DYNAMICcallbackList_H

#include <stddef.h>

#include "timers.h"

typedef struct CallbackList
{
    TimerCallback *callbacks; // Dynamic array of callbacks
    size_t size;              // Number of registered callbacks
    size_t capacity;          // Current capacity of the array
} CallbackList;

/**
 * Initializes a CallbackList
 */
void callbackList_init(CallbackList *list);

/**
 * Appends a callback to the list
 */
void callbackList_append(CallbackList *list, TimerCallback callback);

/**
 * Executes all callbacks in the list
 * @return 1 if the stop flag was set by any callback, 0 otherwise
 */
int callbackList_executeAll(CallbackList *list);

/**
 * Frees the memory of the list
 */
void callbackList_free(CallbackList *list);

#endif /* DYNAMICcallbackList_H */
