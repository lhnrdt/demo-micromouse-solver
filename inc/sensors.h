/* 
 * File:   sensors.h
 * Author: proto
 * 
 * 4 Sensors: IR Sharp measuring voltage (5x15cm) sides 
 * 1 Sensors: IR Sharp measuring voltage (5x30cm) front
 * 
 * Created on December 6, 2023, 1:56 PM
 */

#ifndef SENSORS_H
#define	SENSORS_H

#define SENSOR_1_RANGE 15
#define SENSOR_2_RANGE 15
#define SENSOR_3_RANGE 15
#define SENSOR_4_RANGE 15
#define SENSOR_5_RANGE 30

typedef struct {
    float left;
    float right;
    float front;
} sensorData;

typedef struct {
    //                  NESW
    // walls bitfield 0b0001
    // position
    // orientation
} MouseState;

float convertSensorData(int measurement, int sensorID);

float getTrackingError(void);

/***
 * Kallman filter?
*/
MouseState measureState(void);



#endif	/* SENSORS_H */

