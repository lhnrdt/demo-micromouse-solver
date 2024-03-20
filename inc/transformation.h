#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

typedef struct {
    float x;
    float y;
} Vector2;

typedef struct {
    float x;
    float y;
    float theta;
} Transformation;

void transformation_transform(Vector2* vector, Transformation* transformation);
void transformation_add(Vector2* vector, Vector2* other);
void transformation_normalize(Vector2* vector);
float transformation_norm(Vector2* vector);
float transformazion_dot(Vector2* vector, Vector2* other);

#endif