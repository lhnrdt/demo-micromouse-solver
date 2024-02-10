#include "sensors.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

Sensor **sensors_create(size_t bufferSize, size_t sensorTypes[])
{
    size_t numSensors = sizeof(sensorTypes) / sizeof(sensorTypes[0]);
    Sensor **sensors = (Sensor **)malloc(numSensors * sizeof(Sensor *)); // Allocate memory for the sensors

    for (size_t i = 0; i < numSensors; i++)
    {
        sensors[i] = (Sensor *)malloc(sizeof(Sensor)); // Allocate memory for the sensor
        sensors[i]->type = sensorTypes[i];
        sensors[i]->lastReadings = cBuffer_create(bufferSize); // Create the buffer for the sensor
    }

    return sensors;
}

void sensors_destroy(Sensor **sensors)
{
    size_t numSensors = sizeof(sensors) / sizeof(sensors[0]);
    for (size_t i = 0; i < numSensors; i++)
    {
        cBuffer_destroy(sensors[i]->lastReadings); // Destroy the buffer for the sensor
        free(sensors[i]);                          // Free the memory for the sensor
    }
    free(sensors); // Free the memory for the sensors
}

void sensors_pushReading(Sensor *sensor, int value)
{
    cBuffer_add(sensor->lastReadings, value);
}

int sensors_peekReading(Sensor *sensor)
{
    return cBuffer_peek(sensor->lastReadings);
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

void sensors_simRequestEnableAll(int enable, void (*TXfunction)(int8_t))
{
    TXfunction(ACTUATOR_ID);
    TXfunction(enable ? ENABLE_ALL_SENSORS : DISABLE_ALL_SENSORS);
}

void sensors_simRequestEnableTX(int enable, void (*TXfunction)(int8_t))
{
    TXfunction(ACTUATOR_ID);
    TXfunction(enable ? ENABLE_TX : DISABLE_TX);
}
