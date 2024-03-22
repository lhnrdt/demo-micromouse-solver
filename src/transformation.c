#include "transformation.h"
#include <math.h>

void transformation_transform(Vector2 *vector, Transformation *transformation)
{
    float x = cos(transformation->theta) * vector->x - sin(transformation->theta) * vector->y + transformation->x;
    float y = sin(transformation->theta) * vector->x + cos(transformation->theta) * vector->y + transformation->y;
    vector->x = x;
    vector->y = y;
}

void transformation_add(Vector2 *vector, Vector2 *other)
{
    vector->x += other->x;
    vector->y += other->y;
}

void transformation_normalize(Vector2 *vector)
{
    float norm = transformation_norm(vector);
    vector->x /= norm;
    vector->y /= norm;
}

float transformation_norm(Vector2 *vector)
{
    return sqrt(vector->x * vector->x + vector->y * vector->y);
}

float transformation_dot(Vector2 *vector, Vector2 *other)
{
    return vector->x * other->x + vector->y * other->y;
}