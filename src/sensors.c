#include "sensors.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Converts the sensor reading to distance in mm
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensors_adc_to_distance_mm(unsigned int value12Bit)
{
    // Define the sensor curve as a static array
    static const unsigned int sensorCurve[][2] = SENSORS_CURVE;
    static const uint8_t numPoints = sizeof(sensorCurve) / sizeof(sensorCurve[0]);

    // Handle out-of-range ADC values directly
    if (value12Bit >= sensorCurve[0][0])
    {
        return (uint8_t)sensorCurve[0][1]; // Minimum distance
    }
    if (value12Bit <= sensorCurve[numPoints - 1][0])
    {
        return (uint8_t)sensorCurve[numPoints - 1][1]; // Maximum distance
    }

    // Perform binary search to quickly find the correct interval
    uint8_t low = 0;
    uint8_t high = numPoints - 1;

    // return value12Bit;
    // return sensorCurve[5][1];
    while (low < high - 1)
    { // Continue until we find the correct interval
        uint8_t mid = (low + high) / 2;
        if (value12Bit <= sensorCurve[mid][0])
        {
            low = mid;
        }
        else
        {
            high = mid;
        }
    }

    // Interpolate linearly between the two points
    unsigned int x1 = sensorCurve[low][0];
    unsigned int x2 = sensorCurve[high][0];
    unsigned int y1 = sensorCurve[low][1];
    unsigned int y2 = sensorCurve[high][1];

    return (uint8_t)(y1 + ((y2 - y1) * (x1 - value12Bit)) / (x1 - x2));
}
