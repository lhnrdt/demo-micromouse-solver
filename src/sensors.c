#include "sensors.h"
#include "IO.h"
#include "UART.h"
#include <math.h>
#include <stdio.h>

// List of sensors {type, lastReadings, bytesExpected}

cBuffer distanceSensorFrontBuffer = {.head = 0, .tail = 0, .count = 0};
cBuffer distanceSensorDiagLeftBuffer = {.head = 0, .tail = 0, .count = 0};
cBuffer distanceSensorDiagRightBuffer = {.head = 0, .tail = 0, .count = 0};
cBuffer encoderSensorLeftBuffer = {.head = 0, .tail = 0, .count = 0};
cBuffer encoderSensorRightBuffer = {.head = 0, .tail = 0, .count = 0};

Sensor distanceSensorFront = {0, &distanceSensorFrontBuffer, 2};
Sensor distanceSensorDiagLeft = {0, &distanceSensorDiagLeftBuffer, 2};
Sensor distanceSensorDiagRight = {0, &distanceSensorDiagRightBuffer, 2};
Sensor encoderSensorLeft = {1, &encoderSensorLeftBuffer, 2};
Sensor encoderSensorRight = {1, &encoderSensorRightBuffer, 2};

Sensor *sensors[5] = {
    &distanceSensorDiagLeft,
    &distanceSensorDiagRight,
    &distanceSensorFront,
    &encoderSensorLeft,
    &encoderSensorRight,
};

void sensors_pushReading(uint8_t id, int value)
{
    IO_LED6 = !IO_LED6;
    cBuffer_add(sensors[id]->lastReadings, value);
}

int sensors_peekReading(uint8_t id)
{
    return cBuffer_peek(sensors[id]->lastReadings);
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