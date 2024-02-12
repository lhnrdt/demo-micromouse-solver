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
    // indicate if buffer A or B is being written to
    IO_LED4 = DMA_UARTwritingBufferA;
}

int stopInfrontOfWall(void)
{
    IO_LED4 = SIM_SENSOR_DIAG_LEFT < 2000 ? LEDON : LEDOFF;
    IO_LED5 = SIM_SENSOR_RIGHT < 2000 ? LEDON : LEDOFF;
    IO_LED6 = SIM_SENSOR_FRONT < 2000 ? LEDON : LEDOFF;
    IO_LED7 = SIM_SENSOR_LEFT < 2000 ? LEDON : LEDOFF;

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

int timerCallback(void)
{
    IO_LED7 = !IO_LED7;
    UART_printSensorData();
    return 0;
}

int main()
{
    boot_setup();

    // register the callback for the switch
    switches_registerSW1Callback(&clearWaitFlag);

    // register the callback for the DMA channel 0 (just for debugging purposes)
    // DMA_registerChannel0Callback(&dmaCompleteCallback);

    IO_LED4 = LEDON;
    IO_LED5 = LEDON;
    IO_LED6 = LEDON;
    // wait for the simulator to be ready
    while (waitForStart) {}

    // request sensor stream
    simulation_requestEnableAllSensors(1, &UART_TX1);
    simulation_requestEnableTXSensors(1, &UART_TX1);

    // count down (LEDs will turn off one by one)
    countDown(800);

    // start driving forward
    simulation_setMotorVoltage(0, 0.5, &UART_TX1);
    simulation_setMotorVoltage(1, 0.5, &UART_TX1);

    // start timer to check for wall in front
    timers_initTimerInMS(1, 25, &stopInfrontOfWall);
    timers_startTimer(1);

    while (1)
    {
    }

    return 0;
}