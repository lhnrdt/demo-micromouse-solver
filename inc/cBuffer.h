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

/**
 * @brief Creates a circular buffer
 * @param size The size of the buffer
 */
cBuffer *cBuffer_create(size_t size);

/**
 * @brief Destroys a circular buffer
 * @param buffer The buffer to destroy
 */
void cBuffer_destroy(cBuffer *buffer);

/**
 * @brief Adds an item to the buffer
 * @param buffer The buffer
 * @param item The item to add
 */
void cBuffer_add(cBuffer *buffer, int item);

/**
 * @brief Peeks the next item in the buffer
 * @param buffer The buffer
 * @return The next item
 */
int cBuffer_peek(cBuffer *buffer);

#endif /* CBUFFER_H */