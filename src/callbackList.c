#include "callbackList.h"
#include <stdlib.h> // for malloc, free

/**
 * Initializes a CallbackList
 */
void callbackList_init(CallbackList *list)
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
        UART_TX1String("Error: Memory allocation failed in callbackList::init\n");
        while (1) {}
    }
}

/**
 * Ensures that the capacity of the list is sufficient, reallocates the array if necessary
 */
void callbackList_ensureCapacity(CallbackList *list)
{
    if (list->size == list->capacity)
    {
        list->capacity *= 2; // Double the capacity
        list->callbacks = realloc(list->callbacks, list->capacity * sizeof(TimerCallback));

        if (list->callbacks == NULL)
        {
            // Memory allocation failed (not enough space on heap)
            UART_TX1String("Error: Memory reallocation failed in callbackList::ensureCapacity\n");
            while (1) {}
        }
    }
}

/**
 * Appends a callback to the list
 */
void callbackList_append(CallbackList *list, TimerCallback callback)
{
    callbackList_ensureCapacity(list);
    list->callbacks[list->size] = callback;
    list->size++;
}

void callbackList_remove(CallbackList *list, size_t index)
{
    for (size_t i = index; i < list->size - 1; i++)
    {
        list->callbacks[i] = list->callbacks[i + 1];
    }
    list->size--;
}

/**
 * Executes all callbacks in the list
 * @return 1 if the list is empty, 0 otherwise
 */
int callbackList_executeAll(CallbackList *list)
{
    if (list->size == 0)
    {
        return 1;
    }
    for (size_t i = 0; i < list->size; i++)
    {
        TimerCallback callback = list->callbacks[i];
        if (callback())
        {
            callbackList_remove(list, i);
        }
    }
    return 0;
}

/**
 * Frees the memory of the list
 */
void callbackList_free(CallbackList *list)
{
    free(list->callbacks);
    list->callbacks = NULL;
    list->size = 0;
    list->capacity = 0;
}
