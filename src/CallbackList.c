#include "CallbackList.h"
#include <stdlib.h> // for malloc, free

/**
 * Initializes a TimerCallbackList
 */
void CallbackList_init(TimerCallbackList *list)
{
    // Free the memory if it was already allocated
    if (list->callbacks != NULL)
    {
        free(list->callbacks);
    }
    list->size = 0;
    list->capacity = 1; // Start with some initial capacity

    list->callbacks = malloc(list->capacity * sizeof(TimerCallback));

    if (list->callbacks == NULL)
    {
        // Memory allocation failed (not enough space on heap)
        while (1) {}
    }
}

/**
 * Ensures that the capacity of the list is sufficient, reallocates the array if necessary
 */
void dynamicCallbacklist_ensureCapacity(TimerCallbackList *list)
{
    if (list->size == list->capacity)
    {
        list->capacity *= 2; // Double the capacity
        list->callbacks = realloc(list->callbacks, list->capacity * sizeof(TimerCallback));
    }
}

/**
 * Appends a callback to the list
 */
void dynamicCallbacklist_append(TimerCallbackList *list, TimerCallback callback)
{
    dynamicCallbacklist_ensureCapacity(list);
    list->callbacks[list->size] = callback;
    list->size++;
}

/**
 * Executes all callbacks in the list
 * @return 1 if the stop flag was set by any callback, 0 otherwise
 */
int dynamicCallbacklist_executeAll(TimerCallbackList *list)
{
    int stopFlag = 0;
    for (size_t i = 0; i < list->size; i++)
    {
        TimerCallback callback = list->callbacks[i];
        stopFlag |= callback();
    }
    return stopFlag;
}

/**
 * Frees the memory of the list
 */
void dynamicCallbacklist_free(TimerCallbackList *list)
{
    free(list->callbacks);
    list->callbacks = NULL;
    list->size = 0;
    list->capacity = 0;
}
