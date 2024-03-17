#include "sensors.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

uint8_t sensors_to_distance_mm_poly5(unsigned int value12Bit)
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

/**
 * @deprecated This function is deprecated and will be removed in the future. Use sensors_to_distance_mm_poly5 instead.
 */
uint8_t calculateDistance(unsigned int voltageInput)
{
    static const double coefficients[] = {1438.11642, -9.46129273, 0.0318436211, -6.42073605e-5, 8.36056983e-8, -7.28521217e-11, 4.28993702e-14, -1.68466943e-17, 4.22498166e-21, -6.11801329e-25, 3.89047357e-29};
    static const unsigned int minVoltage = 370;
    static const unsigned int maxVoltage = 2580;

    if (voltageInput > maxVoltage)
    {
        return 0; // Changed to 255 to indicate error within uint8_t range
    }
    if (voltageInput < minVoltage)
    {
        return 255;
    }

    double voltage = (double)voltageInput;
    double voltagePow = 1;
    double distance = 0;
    for (int i = 0; i < 11; i++)
    {
        distance += coefficients[i] * voltagePow;
        voltagePow *= voltage;
    }

    if (distance > 255)
    {
        return 255; // Could also indicate an overflow error
    }
    return (uint8_t)distance;
}

uint8_t sensors_to_distance_mm(unsigned int value12Bit)
{
    uint8_t distanceInMM = sensors_to_distance_mm_poly5(value12Bit);
}
