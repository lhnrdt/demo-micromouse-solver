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
#include <stdint.h>

#define ACTUATOR_ID 2

#define ENABLE_ALL_SENSORS 0x02
#define DISABLE_ALL_SENSORS 0x03
#define ENABLE_SEND 0x01
#define DISABLE_SEND 0x00

#define SENSOR_BUFFER_SIZE 3

#define ENABLE_ACK_SENSOR_READING 1

typedef struct
{
    int32_t items[SENSOR_BUFFER_SIZE];
    int head;
    int tail;
    int count;
} RingBuffer;

void pushToBuffer(RingBuffer *s, int32_t value);
int32_t getNewest(RingBuffer *s);
int32_t getOldest(RingBuffer *s);

typedef struct
{
    int type;                 // 0 for distance, 1 for encoder
    RingBuffer *lastReadings; // max 2 bytes of data
    unsigned short bytesExpected;
} Sensor;

// List of sensors
extern Sensor *sensors[5];

void pushSensorReading(uint8_t id, int32_t value);

void txUART1AckSensorReading(uint8_t id, int32_t value);

int32_t peekSensorReading(uint8_t id);

void processSensorReadingFromUART(uint8_t byte);

/**
 * @brief Converts the sensor reading to distance in mm using a 4th degree polynomial
 * (works best for now, needs further testing)
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensor_to_distance_mm_poly4(unsigned short value12Bit);

/**
 * @brief Converts the sensor reading to distance in mm using a 5th degree polynomial
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensor_to_distance_mm_poly5(unsigned short value12Bit);

/**
 * @brief Converts the sensor reading to distance in mm using a logarithmic function
 * @param value12Bit The sensor reading
 * @return The distance in mm
 */
uint8_t sensor_to_distance_mm_log(unsigned short value12Bit);

void requestEnableAllSensors(int enable);
void requestEnableSend(int enable);

#endif /* SENSORS_H */
