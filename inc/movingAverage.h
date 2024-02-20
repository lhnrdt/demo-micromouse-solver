#ifndef MOVING_AVERAGE_H
#define MOVING_AVERAGE_H

typedef struct {
    int *data;
    int windowSize;
    int index;
    int sum;
} MovingAverage;

void movingAverage_init(MovingAverage *ma, int windowSize);

int movingAverage_next(MovingAverage *ma, int value);


#endif // MOVING_AVERAGE_H