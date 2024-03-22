#include "cBuffer.h"
#include <stdlib.h>

cBuffer *cBuffer_create(size_t size)
{
    cBuffer *buffer = (cBuffer *)malloc(sizeof(cBuffer) + size * sizeof(int));

    if (buffer == NULL)
    {
        UART_TX1String("Error: Memory allocation failed in cBuffer::create\n");
        while (1)
        {
        }
    }
    buffer->size = size;
    buffer->head = 0;
    buffer->tail = 0;
    buffer->count = 0;
    return buffer;
}

void cBuffer_destroy(cBuffer *buffer)
{
    free(buffer);
}

void cBuffer_add(cBuffer *buffer, int value)
{
    buffer->items[buffer->head] = value;
    buffer->head = (buffer->head + 1) % buffer->size;

    if (buffer->count < buffer->size)
    {
        buffer->count++;
    }
    else
    {
        buffer->tail = (buffer->tail + 1) % buffer->size; // remove the oldest value
    }
}

int cBuffer_peek(cBuffer *buffer)
{
    if (buffer->count == 0)
        return -1;
    int newestIndex = (buffer->head == 0) ? buffer->size - 1 : buffer->head - 1;
    return buffer->items[newestIndex];
}