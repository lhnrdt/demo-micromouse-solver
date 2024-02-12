/*
 * File:   simulation.h
 * Author: proto
 *
 * Created on February 11, 2024, 12:54 PM
 */

#ifndef SIMULATION_H
#define SIMULATION_H
#include <stdint.h>
#include "DMA.h"

#define ENABLE_ACK_SENSOR_READING 0
#define ACTUATOR_ID 2

#define REQUEST_START_MESSAGE 0x01
#define REQUEST_STOP_MESSAGE 0x00
#define ENABLE_ALL_SENSORS 0x02
#define DISABLE_ALL_SENSORS 0x03
#define ENABLE_TX 0x01
#define DISABLE_TX 0x00

#define SIM_LEFT_SENSOR COMBINE_MSB_LSB(DMA_rawSimSensorData, 0)
#define SIM_RIGHT_SENSOR COMBINE_MSB_LSB(DMA_rawSimSensorData, 1)
#define SIM_FRONT_SENSOR COMBINE_MSB_LSB(DMA_rawSimSensorData, 2)
#define SIM_POS1CNT COMBINE_MSB_LSB(DMA_rawSimSensorData, 3) // absolute encoder1 count
#define SIM_POS2CNT COMBINE_MSB_LSB(DMA_rawSimSensorData, 4) // absolute encoder2 count

/**
 * @brief Sends a start message to the simulation
 * @param txFunction The function to transmit the start message
 */
void simulation_sendStartMessage(void (*txFunction)(int8_t));

/**
 * @brief Sends a stop message to the simulation
 * @param txFunction The function to transmit the stop message
 */
void simulation_sendStopMessage(void (*txFunction)(int8_t));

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

void simulation_parseByteArray(int8_t *data, size_t size, size_t *sensorId, int *reading);

#endif /* SIMULATION_H */
