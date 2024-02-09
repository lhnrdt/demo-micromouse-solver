/*
 * File:   cBuffer.h
 *
 * Defines a circular buffer data structure.
 */

#ifndef CBUFFER_H
#define CBUFFER_H

#include <stddef.h>
#include <stdint.h>

typedef struct
{
    int head;
    int tail;
    int count;
    size_t size;
    int items[];
} cBuffer;

cBuffer *cBuffer_create(size_t size);
void cBuffer_destroy(cBuffer *buffer);
void cBuffer_add(cBuffer *buffer, int item);
int cBuffer_peek(cBuffer *buffer);

#endif /* CBUFFER_H */