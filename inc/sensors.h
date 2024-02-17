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
#include "config.h"
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    size_t type;
    int data;
} Sensor;

#define SENSORS_IO1 adcData[0]         // SENSOR IO1 DMA Location
#define SENSORS_TEST_SENSOR adcData[1] // SENSOR TEST_SENSOR DMA Location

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
