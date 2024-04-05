#include "callbackList.h"
#include <stdlib.h> // for malloc, free

/**
 * Initializes a CallbackList
 */
int callbackList_init(CallbackList **list_ptr)
{
    *list_ptr = malloc(sizeof(CallbackList));
    if (*list_ptr == NULL)
    {
        return 1;
    }
    (*list_ptr)->head = NULL;
    (*list_ptr)->tail = NULL;
    return 0;
}

/**
 * Appends a callback to the list
 */
int callbackList_append(CallbackList *list, TimerCallback callback)
{
    if (list == NULL)
    {
        return 1;
    }
    CallbackNode *newCallback = malloc(sizeof(CallbackNode));
    if (newCallback == NULL)
    {
        return 1;
    }
    newCallback->callback = callback;
    newCallback->next = NULL;
    if (list->head == NULL)
    {
        newCallback->prev = NULL;
        list->head = newCallback;
        list->tail = newCallback;
    }
    else
    {
        newCallback->prev = list->tail;
        list->tail->next = newCallback;
        list->tail = newCallback;
    }
    return 0;
}

int removeCallback(CallbackList *list, CallbackNode *callback)
{
    if (list == NULL) return 1;

    if (list->head == callback)
    {
        list->head = callback->next;
        free(callback);
    }
    else if (list->tail == callback)
    {
        list->tail = callback->prev;
        free(callback);
    }
    else
    {
        callback->prev->next = callback->next;
        callback->next->prev = callback->prev;
        free(callback);
    }
    return 0;
}

/**
 * Executes all callbacks in the list
 * @return 1 if the list is empty, 0 otherwise
 */
int callbackList_executeAll(CallbackList *list)
{
    if (list == NULL) return 1;

    CallbackNode *current = list->head;
    CallbackNode *next = NULL;

    if (current == NULL) return 1;
    while (current != NULL)
    {
        next = current->next;
        if (current->callback())
        {
            if (removeCallback(list, current)) return 1;
        }
        current = next;
    }
    return 0;
}
