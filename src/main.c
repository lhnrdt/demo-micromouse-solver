/*
 * File:   main.c
 * Author: Alexander Lenz
 *
 * Created on 27 Nov 2020, 09:36
 */

/// Include headers-------------------------------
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

int main()
{
    boot_setup();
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

    while (1)
    {
    }

    return 0;
}
