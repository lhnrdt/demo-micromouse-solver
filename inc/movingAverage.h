#ifndef MOVING_AVERAGE_H
#define MOVING_AVERAGE_H
#include <stdint.h>

typedef struct {
    uint8_t *data;
    int windowSize;
    int index;
    uint16_t sum;
    float average;

} MovingAverage;

void movingAverage_init(MovingAverage *ma, int windowSize);

void movingAverage_update(MovingAverage *ma, uint8_t value);


#endif // MOVING_AVERAGE_H