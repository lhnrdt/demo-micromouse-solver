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

/**
 * @brief Converts the sensor reading to distance in mm using a 4th degree polynomial
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
double sensor_to_distance_mm_poly4(unsigned int value12Bit);

/**
 * @brief Converts the sensor reading to distance in mm using a 5th degree polynomial
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
double sensor_to_distance_mm_poly5(unsigned int value12Bit);

/**
 * @brief Converts the sensor reading to distance in mm using a logarithmic function
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
double sensor_to_distance_mm_log(unsigned int value12Bit);

#endif /* SENSORS_H */
