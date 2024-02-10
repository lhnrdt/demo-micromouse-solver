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

#include "IO.h"
#include "PLL.h"
#include "UART.h"
#include "motors.h"
#include "sensors.h"
#include "switches.h"
#include "timers.h"
#include <libpic30.h>

volatile int waitForStart = 1;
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
        motors_simSetVoltage(0, 0.0, &UART_TX1);
        motors_simSetVoltage(1, 0.0, &UART_TX1);
        return 1; // stop timer flag
    }

    return 0; // continue timer flag
}

int main()
{
    boot_setup();

    // create sensors
    size_t sensorTypes[] = {
        DISTANCE_SENSOR,
        DISTANCE_SENSOR,
        DISTANCE_SENSOR,
        ENCODER_SENSOR,
        ENCODER_SENSOR,
    };
    Sensor **sensors = sensors_create(10, sensorTypes);

    // register the callback for the switch
    switches_registerSW1Callback(&clearWaitFlag);

    // initialize the timer for the obstacle detection
    timers_initTimerInMS(1, 100, &checkObstacleFront);
    timers_startTimer(1);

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
    sensors_simRequestEnableAll(1, &UART_TX1);
    sensors_simRequestEnableTX(1, &UART_TX1);

    // start driving forward
    motors_simSetVoltage(0, 0.5, &UART_TX1);
    motors_simSetVoltage(1, 0.5, &UART_TX1);

    while (1)
    {
    }

    sensors_destroy(sensors);
    return 0;
}
