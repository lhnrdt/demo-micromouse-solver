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

Sensor frontSensor = {.type = DISTANCE_SENSOR, .data = 0};
Sensor leftSensor = {.type = DISTANCE_SENSOR, .data = 0};
Sensor rightSensor = {.type = DISTANCE_SENSOR, .data = 0};
Sensor *sensors[] = {&leftSensor, &rightSensor, &frontSensor};

/**
 * @brief Clears the wait flag
 */
void clearWaitFlag()
{
    waitForStart = 0;
}

int checkObstacleFront(Sensor *sensor)
{
    int frontSensorReading = sensors_getReading(sensor);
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

void DMAcompleteCallback()
{
    size_t sensorId;
    int reading;

    switch (sensorId)
    {
    case 0:
        IO_LED4 = !IO_LED4;
        break;

    case 1:
        IO_LED5 = !IO_LED5;
        break;

    case 2:
        IO_LED6 = !IO_LED6;
        break;

    default:
        break;
    }

    simulation_parseByteArray(DMA_rawSimSensorData, RAW_SENSOR_BUFFER_SIZE, &sensorId, &reading);
    sensors_updateReading(sensors[sensorId], reading);
}

int timerHandler()
{
    return checkObstacleFront(&frontSensor);
}

int main()
{
    boot_setup();

    DMA_registerChannel0Callback(&DMAcompleteCallback);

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
    simulation_requestEnableAllSensors(1, &UART_TX1);
    simulation_requestEnableTXSensors(1, &UART_TX1);

    // start driving forward
    simulation_setMotorVoltage(0, 0.5, &UART_TX1);
    simulation_setMotorVoltage(1, 0.5, &UART_TX1);
    timers_initTimerInMS(1, 500, &timerHandler);
    timers_startTimer(1);

    while (1)
    {
    }

    // sensors_destroy(sensors);
    return 0;
}
