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

int uartTest(void)
{
    IO_LED7 = !IO_LED7;
    UART_TX1String("Hello, world!\n");
    return 0;
}

int main()
{
    boot_setup();

    // timers_initTimerInMS(1, 500);
    // timers_registerTimer1Callback(&uartTest);
    // timers_startTimer(1);

    while (1) {}

    return 0;
}