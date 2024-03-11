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
#include "bluetooth.h"
#include "motors.h"
#include "sensors.h"
#include "simulation.h"
#include "switches.h"
#include "timers.h"
#include <libpic30.h>

int uartTest(void)
{
    IO_LED7 = !IO_LED7;
    static int a = 0;
    if (a)
    {

        uint8_t data[4] = {0x01, 0x02, 0x03, 0x04};
        bluetooth_writeVisualizerPacket(data, 4);
    }
    else
    {
        uint8_t data[4] = {0x05, 0x06, 0x07, 0x08};
        bluetooth_writeVisualizerPacket(data, 4);
    }
    a = !a;
    return 0;
}

int startStream(void)
{
    timers_startTimer(1);
}

int main()
{
    boot_setup();

    timers_initTimerInMS(1, 200);
    timers_registerTimer1Callback(&uartTest);

    switches_registerSW1Callback(&startStream);

    while (1) {}

    return 0;
}