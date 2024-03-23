#include "sensors.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

uint8_t sensors_to_distance_mm(unsigned int value12Bit)
{
    // Calculating the distance in mm
    double distance_in_mm = // Calculate the distance using the 5th degree polynomial
        SENSORS_POLY5_A * pow(value12Bit, 5) +
        SENSORS_POLY5_B * pow(value12Bit, 4) +
        SENSORS_POLY5_C * pow(value12Bit, 3) +
        SENSORS_POLY5_D * pow(value12Bit, 2) +
        SENSORS_POLY5_E * value12Bit +
        SENSORS_POLY5_F;

    // If the distance is greater than 255, return 255
    if (distance_in_mm > SENSORS_MAX_GOOD_READING_MM)
    {
        return SENSORS_MAX_GOOD_READING_MM;
    }

    return (uint8_t)distance_in_mm;
}
