#include "movingAverage.h"

void movingAverage_init(MovingAverage *ma, int windowSize)
{
    ma->windowSize = windowSize;
    ma->data = (float*)malloc(windowSize * sizeof(float));
    ma->index = 0.0;
    ma->sum = 0.0;
    ma->average = 0.0;
}

void movingAverage_update(MovingAverage *ma, float value)
{
    ma->sum -= ma->data[ma->index];
    ma->data[ma->index] = value;
    ma->sum += value;
    ma->index = (ma->index + 1) % ma->windowSize;
    ma->average = ma->sum / ma->windowSize;
}