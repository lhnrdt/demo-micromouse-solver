#include "movingAverage.h"

void movingAverage_init(MovingAverage *ma, int windowSize)
{
    ma->windowSize = windowSize;
    ma->data = (float *)malloc(windowSize * sizeof(float));
    ma->index = 0;
    ma->sum = 0;
}

int movingAverage_next(MovingAverage *ma, float value)
{
    ma->sum -= ma->data[ma->index];
    ma->data[ma->index] = value;
    ma->sum += value;
    ma->index = (ma->index + 1) % ma->windowSize;
    return ma->sum / ma->windowSize;
}