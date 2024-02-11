/*
 *
 * ________             ______       ________      _________           _____
 * ___  __/___  ___________  /__________  __ \___________  /_____________  /_
 * __  /  _  / / /_  ___/_  __ \  __ \_  /_/ /  __ \  __  /_  _ \_  __ \  __/
 * _  /   / /_/ /_  /   _  /_/ / /_/ /  _, _// /_/ / /_/ / /  __/  / / / /_
 * /_/    \__,_/ /_/    /_.___/\____//_/ |_| \____/\__,_/  \___//_/ /_/\__/
 *
 * File:   main.c
 *
 */

#include "boot.h"
#include "configBits.h"
#include "xc.h"
#include <stdio.h>

#include "DMA.h"
#include "IO.h"
#include "PLL.h"
#include "UART.h"
#include "motors.h"
#include "sensors.h"
#include "simulation.h"
#include "switches.h"
#include "timers.h"
#include <libpic30.h>

volatile int waitForStart = 1;

// create sensors
size_t sensorTypes[] = {
    DISTANCE_SENSOR,
    DISTANCE_SENSOR,
    DISTANCE_SENSOR,
    ENCODER_SENSOR,
    ENCODER_SENSOR,
};

Sensor **sensors;
Sensor *frontSensor;
int frontSensorReading;

/**
 * @brief Clears the wait flag
 */
void clearWaitFlag()
{
    waitForStart = 0;
}

int checkObstacleFront(Sensor *sensor)
{
    int frontSensorReading = sensors_peekReading(sensor);
    if (ENABLE_ACK_SENSOR_READING)
    {
        UART1_TXsensorReading(2, sensor->type, frontSensorReading);
    }

    if (frontSensorReading < 1000 && frontSensorReading > 0)
    {
        if (ENABLE_ACK_SENSOR_READING)
            UART_TX1String("Obstacle detected, stopping.s..\n");

        // stop the robot
        IO_LED7 = LEDON;
        simulation_setMotorVoltage(0, 0.0, &UART_TX1);
        simulation_setMotorVoltage(1, 0.0, &UART_TX1);
        return 1; // stop timer flag
    }

    return 0; // continue timer flag
}

int timerHandler()
{
    UART_TX1String("Sensor reading: ");
    frontSensor = sensors_getSensor(sensors, 2);
    frontSensorReading = sensors_peekReading(frontSensor);
    char reading[10];
    sprintf(reading, "%d\n", frontSensorReading);
    UART_TX1String(reading);
    return 0; // continue timer flag
}

int main()
{
    boot_setup();
    // DMA_initUARTtoDMA(); // initialize the DMA module for UART1

    // sensors = sensors_create(3, sensorTypes);
    //  simulation_init(sensors);

    // register the callback for the switch
    switches_registerSW1Callback(&clearWaitFlag);

    // wait for the simulator to be ready
    IO_LED4 = LEDON;
    IO_LED5 = LEDON;
    IO_LED6 = LEDON;

    while (waitForStart) {}

    // count down
    __delay_ms(500);
    IO_LED4 = LEDOFF;
    __delay_ms(500);
    IO_LED5 = LEDOFF;
    __delay_ms(500);
    IO_LED6 = LEDOFF;
    __delay_ms(500);

    // request sensor stream
    // simulation_requestEnableAllSensors(1, &UART_TX1);
    // simulation_requestEnableTXSensors(1, &UART_TX1);

    // start driving forward
    // simulation_setMotorVoltage(0, 0.5, &UART_TX1);
    // simulation_setMotorVoltage(1, 0.5, &UART_TX1);

    timers_initTimerInMS(1, 500, &timerHandler);
    timers_startTimer(1);

    while (1)
    {
        simulation_updateSensors();
    }

    // sensors_destroy(sensors);
    return 0;
}
