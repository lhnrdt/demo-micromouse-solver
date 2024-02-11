/*
 * File:   stream.h
 * Author: proto
 *
 * Created on February 11, 2024, 1:14 PM
 */

#ifndef STREAM_H
#define STREAM_H
#include <stddef.h>

typedef struct
{
    unsigned int *data;
    size_t size;
    size_t index;
} Stream;

void stream_init(Stream *stream, unsigned int *data, size_t size);
int stream_data_available(Stream *stream);
int stream_read(Stream *stream, unsigned int *out);

#endif /* STREAM_H */
