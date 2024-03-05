#ifndef MOVING_AVERAGE_H
#define MOVING_AVERAGE_H
#include <stdint.h>

typedef struct {
    float *data;
    int windowSize;
    int index;
    float sum;
    float average;

} MovingAverage;

void movingAverage_init(MovingAverage *ma, int windowSize);

void movingAverage_update(MovingAverage *ma, float value);


#endif // MOVING_AVERAGE_H