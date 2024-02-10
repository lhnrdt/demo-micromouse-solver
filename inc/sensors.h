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

#define ENABLE_ACK_SENSOR_READING 0
#define ACTUATOR_ID 2
#define ENABLE_ALL_SENSORS 0x02
#define DISABLE_ALL_SENSORS 0x03
#define ENABLE_TX 0x01
#define DISABLE_TX 0x00
#define DISTANCE_SENSOR 0
#define ENCODER_SENSOR 1

typedef struct
{
    size_t type;
    cBuffer *lastReadings;
} Sensor;

/**
 * @brief Requests to enable or disable all sensors in the simulation
 * @param enable 1 to enable, 0 to disable
 * @param TXfunction The function to transmit the enable/disable command
 */
void sensors_simRequestEnableAll(int enable, void (*TXfunction)(int8_t));

/**
 * @brief Requests to enable or disable the transmission of sensor readings to the simulation
 * @param enable 1 to enable, 0 to disable
 * @param TXfunction The function to transmit the enable/disable command
 */
void sensors_simRequestEnableTX(int enable, void (*TXfunction)(int8_t));

/**
 * @brief Creates the sensors
 * @param bufferSize The size of the buffer
 * @param sensorTypes The types of the sensors
 */
Sensor **sensors_create(size_t bufferSize, size_t sensorTypes[]);

/**
 * @brief Destroys the sensors
 * @param sensors The sensors to destroy
 */
void sensors_destroy(Sensor **sensors);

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
