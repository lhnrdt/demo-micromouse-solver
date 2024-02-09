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
#include "cBuffer.h"
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    size_t type;
    cBuffer *lastReadings;
} Sensor;

#define DISTANCE_SENSOR 0
#define ENCODER_SENSOR 1

// List of sensors
extern Sensor *sensors[7];

/**
 * @brief Creates the sensors
 * @param bufferSize The size of the buffer
 * @param sensorTypes The types of the sensors
 */
void sensors_create(size_t bufferSize, size_t sensorTypes[]);

/**
 * @brief Pushes a reading to the sensor buffer
 * @param id The sensor id
 * @param value The value to push
 */
void sensors_pushReading(uint8_t id, int value);

/**
 * @brief Peeks the last reading from the sensor buffer
 * @param id The sensor id
 * @return The last reading
 */
int sensors_peekReading(uint8_t id);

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
