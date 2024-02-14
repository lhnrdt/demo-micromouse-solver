/*
 * File:   sensors.h
 * Author: proto
 *
 * 5 Sensors: IR Sharp measuring voltage (5x15cm) sides
 *
 * Created on December 6, 2023, 1:56 PM
 */

#ifndef SENSORS_H
#define SENSORS_H
#include "DMA.h"
#include <stddef.h>
#include <stdint.h>

#define DISTANCE_SENSOR 0
#define ENCODER_SENSOR 1

#define SENSORS_IO_1 adcData[0]        // AN0
#define SENSORS_TEST_SENSOR adcData[1] // AN5

#define SENSORS_ENCODER_PPR 16

typedef struct
{
    size_t type;
    int data;
} Sensor;

/**
 * @brief Pushes a reading to the sensor buffer
 * @param sensor The sensor
 * @param value The reading
 */
void sensors_updateReading(Sensor *sensor, int value);

/**
 * @brief Peeks the reading from the sensor buffer
 * @param sensor The sensor
 * @return The reading
 */
int sensors_getReading(Sensor *sensor);

/**
 * @brief Converts the sensor reading to distance in mm using a 4th degree polynomial
 * (works best for now, needs further testing)
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensors_to_distance_mm_poly4(unsigned short value12Bit);

/**
 * @brief Converts the sensor reading to distance in mm using a 5th degree polynomial
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensors_to_distance_mm_poly5(unsigned short value12Bit);

/**
 * @brief Converts the sensor reading to distance in mm using a logarithmic function
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensors_to_distance_mm_log(unsigned short value12Bit);

#endif /* SENSORS_H */
