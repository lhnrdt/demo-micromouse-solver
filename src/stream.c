#include "stream.h"
#include <stddef.h> // for size_t

void stream_init(Stream *stream, unsigned int *data, size_t size)
{
    stream->data = data;
    stream->size = size;
    stream->index = 0;
}

int stream_data_available(Stream *stream)
{
    return stream->index < stream->size;
}

int stream_read(Stream *stream, unsigned int *out)
{
    if (stream_data_available(stream))
    {
        *out = stream->data[stream->index++];
        return 1; // Success
    }
    else
    {
        return 0; // End of stream
    }
}