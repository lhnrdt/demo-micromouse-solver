#include "sensors.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

uint8_t sensors_to_distance_mm_poly4(unsigned int value12Bit)
{

    // Polynomial coefficients
    double a0 = 152.239264;
    double a1 = -0.136162662;
    double a2 = 5.10223189e-5;
    double a3 = -7.51209366e-9;
    double a4 = 1.66200307e-13;

    // Calculating the distance in mm
    double distance_in_mm = a0 + a1 * value12Bit + a2 * pow(value12Bit, 2) + a3 * pow(value12Bit, 3) + a4 * pow(value12Bit, 4);

    return (uint8_t)distance_in_mm;
}

uint8_t sensors_to_distance_mm_poly5(unsigned int value12Bit)
{

    // Polynomial coefficients
    double a0 = 155.13463;
    double a1 = -0.157756236;
    double a2 = 9.52189525e-5;
    double a3 = -4.33268461e-8;
    double a4 = 1.25604573e-11;
    double a5 = -1.53185219e-15;

    // Calculating the distance in mm
    double distance_in_mm = a0 + a1 * value12Bit + a2 * pow(value12Bit, 2) + a3 * pow(value12Bit, 3) + a4 * pow(value12Bit, 4) + a5 * pow(value12Bit, 5);

    return (uint8_t)distance_in_mm;
}

uint8_t sensors_to_distance_mm_log(unsigned int value12Bit)
{

    // Logarithmic coefficients
    double a = -42.71822236;
    double b = 354.62417659;

    // Ensure the input is not zero to avoid math error
    if (value12Bit == 0)
    {
        return 15; // return max sensor value
    }

    // Calculating the distance in mm
    double distance_in_mm = a * log(value12Bit) + b;

    return (uint8_t)distance_in_mm;
}

uint8_t calculateDistance(unsigned int voltageInput) {
    static const double coefficients[] = {1438.11642, -9.46129273, 0.0318436211, -6.42073605e-5, 8.36056983e-8, -7.28521217e-11, 4.28993702e-14, -1.68466943e-17, 4.22498166e-21, -6.11801329e-25, 3.89047357e-29};
    static const unsigned int minVoltage = 370;
    static const unsigned int maxVoltage = 2580;

    if (voltageInput > maxVoltage) {
        return 0; // Changed to 255 to indicate error within uint8_t range
    }
    if (voltageInput < minVoltage) {
        return 255;
    }

    double voltage = (double)voltageInput;
    double voltagePow = 1;
    double distance = 0;
    for (int i = 0; i < 11; i++) {
        distance += coefficients[i] * voltagePow;
        voltagePow *= voltage;
    }

    if (distance > 255) {
        return 255; // Could also indicate an overflow error
    }
    return (uint8_t)distance;
}



uint8_t sensors_to_distance_mm(unsigned int value12Bit){
    // Polynomial coefficients
    uint8_t distance_in_mm = calculateDistance(value12Bit);

    return distance_in_mm;
}
