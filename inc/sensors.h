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

/**
 * @brief Converts the sensor reading to distance in mm
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensors_to_distance_mm(unsigned short value12Bit);

#if SIM_SIMULATION_MODE
#include "simulation.h"
#define SENSOR_LEFT sensors_to_distance_mm(simulation_getSensorReading(0))       // left sensor reading
#define SENSOR_DIAG_LEFT sensors_to_distance_mm(simulation_getSensorReading(1)) // left diagonal sensor reading
#define SENSOR_FRONT sensors_to_distance_mm(simulation_getSensorReading(2))      // front sensor reading
#define SENSOR_DIAG_RIGHT sensors_to_distance_mm(simulation_getSensorReading(3)) // right diagonal sensor reading
#define SENSOR_RIGHT sensors_to_distance_mm(simulation_getSensorReading(4))      // right sensor reading
#else
#define SENSOR_LEFT sensors_to_distance_mm(DMA_adcData[0])       // left sensor reading
#define SENSOR_DIAG_LEFT sensors_to_distance_mm(DMA_adcData[1])  // left diagonal sensor reading
#define SENSOR_FRONT sensors_to_distance_mm(DMA_adcData[2])      // front sensor reading
#define SENSOR_DIAG_RIGHT sensors_to_distance_mm(DMA_adcData[3]) // right diagonal sensor reading
#define SENSOR_RIGHT sensors_to_distance_mm(DMA_adcData[4])      // right sensor reading
#endif

#endif /* SENSORS_H */
