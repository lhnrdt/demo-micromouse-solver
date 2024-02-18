/*
 * File:   simulation.h
 * Author: proto
 *
 * Created on February 11, 2024, 12:54 PM
 */

#ifndef SIMULATION_H
#define SIMULATION_H
#include "DMA.h"
#include "config.h"
#include <stdint.h>

#define SIM_SENSOR_LEFT simulation_getSensorReading(0)       // left sensor reading
#define SIM_SENSOR_DIAG_LEFT simulation_getSensorReading(1)  // left diagonal sensor reading
#define SIM_SENSOR_FRONT simulation_getSensorReading(2)      // front sensor reading
#define SIM_SENSOR_DIAG_RIGHT simulation_getSensorReading(3) // right diagonal sensor reading
#define SIM_SENSOR_RIGHT simulation_getSensorReading(4)      // right sensor reading
#define SIM_ENCODER_LEFT simulation_getSensorReading(5)      // left encoder reading
#define SIM_ENCODER_RIGHT simulation_getSensorReading(6)     // right encoder reading

/**
 *
 */
int simulation_getSensorReading(uint8_t sensorId);

/**
 * @brief Resets the simulation
 * @param txFunction The function to transmit the start message
 */
void simulation_requestReset(void (*txFunction)(int8_t));

/**
 * @brief Sets the voltage of a motor in the simulation
 * @param actuatorId The actuator ID
 * @param voltage The voltage
 * @param txFunction The function to transmit the voltage command
 */
void simulation_setMotorVoltage(uint8_t actuatorId, float voltage, void (*txFunction)(int8_t));

/**
 * @brief Requests to enable or disable all sensors in the simulation
 * @param enable 1 to enable, 0 to disable
 * @param TXfunction The function to transmit the enable/disable command
 */
void simulation_requestEnableAllSensors(int enable, void (*TXfunction)(int8_t));

/**
 * @brief Requests to enable or disable the transmission of sensor readings to the simulation
 * @param enable 1 to enable, 0 to disable
 * @param TXfunction The function to transmit the enable/disable command
 */
void simulation_requestEnableTXSensors(int enable, void (*TXfunction)(int8_t));

#endif /* SIMULATION_H */
