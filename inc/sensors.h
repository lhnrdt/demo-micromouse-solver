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
#include "transformation.h"
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Converts the sensor reading to distance in mm
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensors_to_distance_mm(unsigned int value12Bit);

#define SENSOR_LEFT sensors_to_distance_mm(DMA_adcBuffer[4])       // left sensor reading
#define SENSOR_DIAG_LEFT sensors_to_distance_mm(DMA_adcBuffer[3])  // left diagonal sensor reading
#define SENSOR_FRONT sensors_to_distance_mm(DMA_adcBuffer[2])      // front sensor reading
#define SENSOR_DIAG_RIGHT sensors_to_distance_mm(DMA_adcBuffer[1]) // right diagonal sensor reading
#define SENSOR_RIGHT sensors_to_distance_mm(DMA_adcBuffer[0])      // right sensor reading

extern const Vector2 sensorCenter;

#endif /* SENSORS_H */
