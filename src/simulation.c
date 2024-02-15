#include <stddef.h>

#include "DMA.h"
#include "UART.h"
#include "motors.h"
#include "sensors.h"
#include "simulation.h"

int simulation_getSensorReading(uint8_t sensorId)
{
    if (DMA_UARTwritingBufferA)
    {
        return COMBINE_MSB_LSB(DMA_UARTwriteBufferB, sensorId);
    }
    else
    {
        return COMBINE_MSB_LSB(DMA_UARTwriteBufferB, sensorId);
    }
}

void simulation_requestReset(void (*txFunction)(int8_t))
{
    // 0x00 byte is send on UART activation, so we skip it here
    txFunction(REQUEST_RESET);
}

void simulation_setMotorVoltage(uint8_t actuatorId, float voltage, void (*txFunction)(int8_t))
{

    // guard simulation actuator and sensor actuator
    if (actuatorId == SIM_SIMULATION_ACTUATOR_ID || actuatorId == SIM_SENSOR_ACTUATOR_ID)
    {
        return;
    }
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
    TXfunction(SIM_SENSOR_ACTUATOR_ID);
    TXfunction(enable ? ENABLE_ALL_SENSORS : DISABLE_ALL_SENSORS);
}

void simulation_requestEnableTXSensors(int enable, void (*TXfunction)(int8_t))
{
    TXfunction(SIM_SENSOR_ACTUATOR_ID);
    TXfunction(enable ? ENABLE_TX : DISABLE_TX);
}