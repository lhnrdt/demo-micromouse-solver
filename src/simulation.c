#include <stddef.h>

#include "DMA.h"
#include "UART.h"
#include "motors.h"
#include "sensors.h"
#include "simulation.h"

int simulation_getSensorReading(uint8_t sensorId)
{
    int arrayIndex = N_SENSORS - 1 - sensorId;
    if (DMA_UARTwritingBufferA)
    {
        return COMBINE_MSB_LSB(DMA_UARTwriteBufferB, arrayIndex);
    }
    else
    {
        return COMBINE_MSB_LSB(DMA_UARTwriteBufferB, arrayIndex);
    }
}

void simulation_sendStartMessage(void (*txFunction)(int8_t))
{
    txFunction(REQUEST_START_MESSAGE);
}

void simulation_sendStopMessage(void (*txFunction)(int8_t))
{
    txFunction(REQUEST_STOP_MESSAGE);
}

void simulation_setMotorVoltage(uint8_t actuatorId, float voltage, void (*txFunction)(int8_t))
{
    // Besides the actuator ID, the DC motors support 11-bit commands, which are transmitted over two bytes.
    // Therefore, sending a voltage command to a DC motor takes 3 bytes.
    // The first byte is the actuator ID
    // voltage = maxVoltage * (commandvalue / (2^bitsOfResolution - 1))
    // commandvalue = voltage / maxVoltage * (2^bitsOfResolution - 1))

    int commandValue = voltage / MOTOR1_MAX_V * ((1 << MOTOR1_BITS_OF_RESOLUTION) - 1);

    // split the commandValue into two bytes
    uint8_t commandValueMSB = commandValue & 0xFF;
    uint8_t commandValueLSB = (commandValue >> 8) & 0xFF;

    // send the command
    txFunction(actuatorId);
    txFunction(commandValueMSB);
    txFunction(commandValueLSB);
}

void simulation_requestEnableAllSensors(int enable, void (*TXfunction)(int8_t))
{
    TXfunction(ACTUATOR_ID);
    TXfunction(enable ? ENABLE_ALL_SENSORS : DISABLE_ALL_SENSORS);
}

void simulation_requestEnableTXSensors(int enable, void (*TXfunction)(int8_t))
{
    TXfunction(ACTUATOR_ID);
    TXfunction(enable ? ENABLE_TX : DISABLE_TX);
}

void simulation_parseByteArray(int8_t *data, size_t size, size_t *sensorId, int *reading)
{
    *sensorId = data[0];
    *reading = (data[1] << 8) | data[2];
}