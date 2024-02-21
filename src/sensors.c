#include "sensors.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>


void sensors_updateReading(Sensor *sensor, int value)
{
    sensor->data = value;
}

int sensors_getReading(Sensor *sensor)
{
    return sensor->data;
}

uint8_t sensors_to_distance_mm_poly4(unsigned short value12Bit)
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

uint8_t sensors_to_distance_mm_poly5(unsigned short value12Bit)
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

uint8_t sensors_to_distance_mm_log(unsigned short value12Bit)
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

uint8_t sensors_to_distance_mm(unsigned short value12Bit){
    return sensors_to_distance_mm_poly5(value12Bit);
}

void sensors_init()
{
    // Initialize the moving average filters
    movingAverage_init(&MA_sensorLeft, SENSORS_FILTER_WINDOW_SIZE);
    movingAverage_init(&MA_sensorDiagonalLeft, SENSORS_FILTER_WINDOW_SIZE);
    movingAverage_init(&MA_sensorFront, SENSORS_FILTER_WINDOW_SIZE);
    movingAverage_init(&MA_sensorDiagonalRight, SENSORS_FILTER_WINDOW_SIZE);
    movingAverage_init(&MA_sensorRight, SENSORS_FILTER_WINDOW_SIZE);
}

void sensors_filterUpdate()
{
    // Update the moving average filters
    movingAverage_update(&MA_sensorLeft, SENSOR_LEFT);
    movingAverage_update(&MA_sensorDiagonalLeft, SENSOR_DIAG_LEFT);
    movingAverage_update(&MA_sensorFront, SENSOR_FRONT);
    movingAverage_update(&MA_sensorDiagonalRight, SENSOR_DIAG_RIGHT);
    movingAverage_update(&MA_sensorRight, SENSOR_RIGHT);
}