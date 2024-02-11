#include <stddef.h>

#include "DMA.h"
#include "motors.h"
#include "sensors.h"
#include "simulation.h"
#include "stream.h"

#include "UART.h"

Sensor **m_sensors;
Stream m_sensorStream;
uint8_t m_buffer[128];

void simulation_init(Sensor **sensors)
{
    m_sensors = sensors;
    unsigned int *data = DMA_rawSimSensorData;
    size_t size = RAW_SENSOR_BUFFER_SIZE;
    stream_init(&m_sensorStream, data, size);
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

int m_interpretByteArrayAsInt(uint8_t *byteArray, int size)
{
    int result = 0;
    for (int i = 0; i < size; i++)
    {
        result |= byteArray[i] << (8 * i);
    }
    return result;
}

int simulation_updateSensors()
{
    if (!stream_data_available(&m_sensorStream))
    {
        return 0;
    }

    int updatedSensorCount = 0;
    while (stream_data_available(&m_sensorStream))
    {
        unsigned int targetSensorIdByte;
        stream_read(&m_sensorStream, &targetSensorIdByte);

        Sensor *targetSensor = sensors_getSensor(m_sensors, targetSensorIdByte);
        int bytesRead = 0;
        while (bytesRead < sensors_getExpectedReadingSize(targetSensor))
        {
            if (stream_data_available(&m_sensorStream))
            {
                unsigned int dataByte;
                stream_read(&m_sensorStream, &dataByte);
                m_buffer[bytesRead++] = dataByte;
            }
        }
        int sensorReading = m_interpretByteArrayAsInt(m_buffer, bytesRead);

        UART1_TXsensorReading((int8_t)targetSensorIdByte, targetSensor->type, sensorReading);
        sensors_pushReading(targetSensor, sensorReading);
        updatedSensorCount++;
    }
    return updatedSensorCount;
}