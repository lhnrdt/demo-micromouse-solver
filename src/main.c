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
#include "main.h"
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

int checkObstacleFront(void)
{
    IO_LED4 = !IO_LED4;
    static int reversing = 0;

    if (!reversing && SIM_FRONT_SENSOR < 1000 && SIM_FRONT_SENSOR > 0)
    {
        // reverse the robot
        IO_LED7 = LEDON;
        reversing = 1;
        simulation_setMotorVoltage(0, -0.3, &UART_TX1);
        simulation_setMotorVoltage(1, -0.3, &UART_TX1);
    }

    if (reversing && SIM_FRONT_SENSOR > 3000)
    {
        // resume driving forward
        IO_LED7 = LEDOFF;
        reversing = 0;
        simulation_setMotorVoltage(0, 0.3, &UART_TX1);
        simulation_setMotorVoltage(1, 0.3, &UART_TX1);
    }

    return 0; // continue timer flag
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

int main()
{
    boot_setup();

    DMA_registerChannel0Callback(&UART_readDMABuffer);

    // register the callback for the switch
    switches_registerSW1Callback(&clearWaitFlag);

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
    simulation_setMotorVoltage(0, 0.3, &UART_TX1);
    simulation_setMotorVoltage(1, 0.3, &UART_TX1);
    timers_initTimerInMS(1, 50, &checkObstacleFront);
    timers_startTimer(1);

    while (1)
    {
    }

    return 0;
}