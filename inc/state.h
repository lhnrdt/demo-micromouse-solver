#ifndef STATE_H
#define STATE_H

typedef struct {
    float x;
    float y;
    float theta;
} State;

void state_init();

void state_get(float *x, float *y, float *theta);

void state_set(float x, float y, float theta);

int state_predict();

int state_update();

#endif // STATE_H