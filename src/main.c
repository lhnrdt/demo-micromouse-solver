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
/**
 * @brief Clears the wait flag
 */
void clearWaitFlag()
{
    waitForStart = 0;
}

void dmaCompleteCallback(void)
{
    IO_LED4 = DMA_UARTwritingBufferA;
}

int checkWalls(void)
{
    IO_LED5 = SIM_SENSOR_RIGHT < 4000 ? LEDON : LEDOFF;
    IO_LED6 = SIM_SENSOR_FRONT < 4000 ? LEDON : LEDOFF;
    IO_LED7 = SIM_SENSOR_LEFT < 4000 ? LEDON : LEDOFF;

    if (SIM_SENSOR_FRONT < 2000 && SIM_SENSOR_FRONT > 0)
    {
        simulation_setMotorVoltage(0, 0, &UART_TX1);
        simulation_setMotorVoltage(1, 0, &UART_TX1);
        return 1;
    }
    return 0;
}

void countDown(int ms)
{
    __delay_ms(ms / 4);
    IO_LED4 = LEDOFF;
    __delay_ms(ms / 4);
    IO_LED5 = LEDOFF;
    __delay_ms(ms / 4);
    IO_LED6 = LEDOFF;
    __delay_ms(ms / 4);
}

void printSensorData(void)
{
    char buffer[10];
    UART_TX1String("Sensor Data: ");
    UART_TX1String(" Left: ");
    sprintf(buffer, "%d", simulation_getSensorReading(0));
    UART_TX1String(buffer);
    UART_TX1String(" Right: ");
    sprintf(buffer, "%d", simulation_getSensorReading(1));
    UART_TX1String(buffer);
    UART_TX1String(" Front: ");
    sprintf(buffer, "%d", simulation_getSensorReading(2));
    UART_TX1String(buffer);
    UART_TX1String(" POS1CNT: ");
    sprintf(buffer, "%d", simulation_getSensorReading(3));
    UART_TX1String(buffer);
    UART_TX1String(" POS2CNT: ");
    sprintf(buffer, "%d", simulation_getSensorReading(4));
    UART_TX1String(buffer);
    UART_TX1String("\n");
}

int timerCallback(void)
{
    IO_LED7 = !IO_LED7;
    printSensorData();
    return 0;
}

int main()
{
    boot_setup();

    // DMA_registerChannel0Callback(&printSensorData);

    // register the callback for the switch
    switches_registerSW1Callback(&clearWaitFlag);
    DMA_registerChannel0Callback(&dmaCompleteCallback);

    // wait for the simulator to be ready
    IO_LED4 = LEDON;
    IO_LED5 = LEDON;
    IO_LED6 = LEDON;

    while (waitForStart) {}

    // request sensor stream
    simulation_requestEnableAllSensors(1, &UART_TX1);
    simulation_requestEnableTXSensors(1, &UART_TX1);

    // count down
    countDown(800);

    // start driving forward
    simulation_setMotorVoltage(0, 0.5, &UART_TX1);
    simulation_setMotorVoltage(1, 0.5, &UART_TX1);

    timers_initTimerInMS(1, 25, &checkWalls);
    timers_startTimer(1);

    while (1)
    {
    }

    return 0;
}