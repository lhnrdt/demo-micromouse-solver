#include "sensors.h"
#include "serialComms.h"
#include <math.h>
#include <stdio.h>
#include "IOconfig.h"
#include <inttypes.h>

// List of sensors {type, lastReadings, bytesExpected}

RingBuffer distanceSensorFrontBuffer = {.head = 0, .tail = 0, .count = 0};
RingBuffer distanceSensorDiagLeftBuffer = {.head = 0, .tail = 0, .count = 0};
RingBuffer distanceSensorDiagRightBuffer = {.head = 0, .tail = 0, .count = 0};
RingBuffer encoderSensorLeftBuffer = {.head = 0, .tail = 0, .count = 0};
RingBuffer encoderSensorRightBuffer = {.head = 0, .tail = 0, .count = 0};

Sensor distanceSensorFront = {0, &distanceSensorFrontBuffer, 2};
Sensor distanceSensorDiagLeft = {0, &distanceSensorDiagLeftBuffer, 2};
Sensor distanceSensorDiagRight = {0, &distanceSensorDiagRightBuffer, 2};
Sensor encoderSensorLeft = {1, &encoderSensorLeftBuffer, 2};
Sensor encoderSensorRight = {1, &encoderSensorRightBuffer, 2};

Sensor *sensors[5] = {
    &distanceSensorDiagLeft,
    &distanceSensorDiagRight,
    &distanceSensorFront,
    &encoderSensorLeft,
    &encoderSensorRight,
};

// Pushes a value onto the stack, if the stack is full, the oldest value is removed
void pushToBuffer(RingBuffer *cb, int32_t value)
{
    cb->items[cb->head] = value;
    cb->head = (cb->head + 1) % SENSOR_BUFFER_SIZE;

    if (cb->count < SENSOR_BUFFER_SIZE)
    {
        cb->count++;
    }
    else
    {
        cb->tail = (cb->tail + 1) % SENSOR_BUFFER_SIZE; // remove the oldest value
    }
}

int32_t getNewest(RingBuffer *cb)
{
    if (cb->count == 0)
    {
        return -1;
    }
    int newestIndex = (cb->head == 0) ? SENSOR_BUFFER_SIZE - 1 : cb->head - 1;
    return cb->items[newestIndex];
}

int32_t getOldest(RingBuffer *cb)
{
    if (cb->count == 0)
    {
        return -1;
    }
    return cb->items[cb->tail];
}

void pushSensorReading(uint8_t id, int32_t value)
{
    LED6 = !LED6;
    if (ENABLE_ACK_SENSOR_READING)
    {
        txUART1string("received sensor reading: ");
        txUART1AckSensorReading(id, value);
    }
    pushToBuffer(sensors[id]->lastReadings, value);
}

void txUART1AckSensorReading(uint8_t id, int32_t value)
{
    char sensorIdString[4];
    char sensorValueString[12];
    char sensorTypeString[32];

    sprintf(sensorIdString, "%d", id);
    sprintf(sensorValueString, "%" PRId32, value);

    switch (sensors[id]->type)
    {
    case 0:
        sprintf(sensorTypeString, "<distance sensor>");
        break;
    case 1:
        sprintf(sensorTypeString, "<encoder sensor>");
        break;
    default:
        sprintf(sensorTypeString, "<unknown sensor>");
        break;
    }

    txUART1string("int32: ");
    txUART1string(sensorTypeString);
    txUART1string(" reading for sensor ");
    txUART1string(sensorIdString);
    txUART1string(" with value ");
    txUART1string(sensorValueString);
    txUART1string("\n");
}

int32_t peekSensorReading(uint8_t id)
{
    return getNewest(sensors[id]->lastReadings);
}

void processSensorReadingFromUART(uint8_t byte)
{
    static uint8_t currentSensorId;
    static unsigned short expectedBytes = 0;
    static int32_t sensorValue = 0;

    // If the expected bytes is 0, then the byte is the sensor id
    if (expectedBytes == 0)
    {
        sensorValue = 0;                                         // reset the sensor value
        currentSensorId = byte;                                  // set the current sensor id
        expectedBytes = sensors[currentSensorId]->bytesExpected; // set the expected bytes
    }
    else
    {
        expectedBytes--;

        // insert the byte into the sensor value at the correct position
        sensorValue |= (byte << (8 * expectedBytes));

        // If the expected bytes is 0, then the sensor value is complete
        if (expectedBytes == 0)
        {
            pushSensorReading(currentSensorId, sensorValue);
        }
    }
}

uint8_t sensor_to_distance_mm_poly4(unsigned short value12Bit)
{

    // Polynomial coefficients
    double a0 = 152.239264;
    double a1 = -0.136162662;
    double a2 = 5.10223189e-5;
    double a3 = -7.51209366e-9;
    double a4 = 1.66200307e-13;

    // Calculating the distance in mm
    double distance_in_mm = a0 + a1 * value12Bit + a2 * pow(value12Bit, 2) + a3 * pow(value12Bit, 3) + a4 * pow(value12Bit, 4);

    return (uint8_t)distance_in_mm;
}

uint8_t sensor_to_distance_mm_poly5(unsigned short value12Bit)
{

    // Polynomial coefficients
    double a0 = 155.13463;
    double a1 = -0.157756236;
    double a2 = 9.52189525e-5;
    double a3 = -4.33268461e-8;
    double a4 = 1.25604573e-11;
    double a5 = -1.53185219e-15;

    // Calculating the distance in mm
    double distance_in_mm = a0 + a1 * value12Bit + a2 * pow(value12Bit, 2) + a3 * pow(value12Bit, 3) + a4 * pow(value12Bit, 4) + a5 * pow(value12Bit, 5);

    return (uint8_t)distance_in_mm;
}

uint8_t sensor_to_distance_mm_log(unsigned short value12Bit)
{

    // Logarithmic coefficients
    double a = -42.71822236;
    double b = 354.62417659;

    // Ensure the input is not zero to avoid math error
    if (value12Bit == 0)
    {
        return 15; // return max sensor value
    }

    // Calculating the distance in mm
    double distance_in_mm = a * log(value12Bit) + b;

    return (uint8_t)distance_in_mm;
}

void requestEnableAllSensors(int enable)
{
    txUART1(ACTUATOR_ID);
    txUART1(enable ? ENABLE_ALL_SENSORS : DISABLE_ALL_SENSORS);
}

void requestEnableSend(int enable)
{
    txUART1(ACTUATOR_ID);
    txUART1(enable ? ENABLE_SEND : DISABLE_SEND);
}