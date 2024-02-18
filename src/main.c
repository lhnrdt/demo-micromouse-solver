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
#include "QEI.h"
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

int driveToWall(void)
{

    if (SIM_SENSOR_FRONT > 4000)
    {
        simulation_setMotorVoltage(SIM_MOTORLEFT_ACTUATOR_ID, 0, &UART_TX1);
        simulation_setMotorVoltage(SIM_MOTORRIGHT_ACTUATOR_ID, 0, &UART_TX1);
        return 1;
    }
    return 0;
}

int toggleLED(void)
{
    IO_LED4 = !IO_LED4;
    IO_LED5 = !IO_LED5;
    IO_LED6 = !IO_LED6;
    return 0;
}

int main()
{
    boot_setup();

    // register the callback for the switch
    switches_registerSW1Callback(&clearWaitFlag);

    // turn on all the LEDs
    IO_LED4 = LEDON;
    IO_LED5 = LEDON;
    IO_LED6 = LEDON;

    // wait for the simulator to be ready
    while (waitForStart) {}

    simulation_requestEnableAllSensors(1, &UART_TX1);
    simulation_requestEnableTXSensors(1, &UART_TX1);

    countDown(1000);

    simulation_setMotorVoltage(SIM_MOTORLEFT_ACTUATOR_ID, .1, &UART_TX1);
    simulation_setMotorVoltage(SIM_MOTORRIGHT_ACTUATOR_ID, .1, &UART_TX1);

    timers_initTimerInMS(1, 100);
    timers_registerTimer1Callback(&toggleLED);
    timers_startTimer(1);

    while (1) {}

    timers_clearTimer1Callbacks();
    return 0;
}