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

#define DISTANCE_SENSOR 0
#define ENCODER_SENSOR 1

#define EXPECTED_SENSOR_READING_SIZE \
    {                                \
        2, 5,                        \
    }

// compile time expression to get the expected sensors reading byte size

typedef struct
{
    size_t type;
    int data;
    size_t expectedBytes;
} Sensor;

/**
 * @brief Creates the sensors
 * @param bufferSize The size of the buffer
 * @param sensorTypes The types of the sensors
 */
Sensor **sensors_create(size_t sensorTypes[]);

/**
 * @brief Destroys the sensors
 * @param sensors The sensors to destroy
 */
void sensors_destroy(Sensor **sensors);

/**
 * @brief Gets the sensor at the specified index
 */
Sensor *sensors_getSensor(Sensor **sensors, size_t index);

/**
 * @brief Gets the expected reading size for a sensor
 * @param sensor The sensor
 * @return The expected reading size
 */
size_t sensors_getExpectedReadingSize(Sensor *sensor);

/**
 * @brief Pushes a reading to the sensor buffer
 * @param sensor The sensor
 * @param value The reading
 */
void sensors_pushReading(Sensor *sensor, int value);

/**
 * @brief Peeks the reading from the sensor buffer
 * @param sensor The sensor
 * @return The reading
 */
int sensors_peekReading(Sensor *sensor);

/**
 * @brief Waits for the sensor to have data
 * @param sensor The sensor
 */
void sensors_waitForData(Sensor *sensor);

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
