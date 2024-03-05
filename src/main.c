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

#include "PLL.h"
#include "QEI.h"
#include "UART.h"
#include "boot.h"
#include "config.h"
#include "configBits.h"
#include "math.h"
#include "motors.h"
#include "timers.h"
#include "xc.h"
#include <libpic30.h>
#include <stdint.h>
#include <stdio.h>
#include "movingAverage.h"

MovingAverage ma_rpm;

int rpmTest()
{
    static float voltage = 0.0;
    static float delta = 0.1;
    static int counter = 0;
    static float average = 0.0;

    if (counter++ > 10)
    {
        counter = 0;
        voltage += delta;
        if (fabs(voltage) > MOTORS_MAX_V)
        {
            delta = -delta;
        }
        SET_MOTOR_RIGHT(voltage);

        IO_LED1 = !IO_LED1;
        UART_TX1(0x33);
        UART_TX1Float(ma_rpm.average);
        UART_TX1Float(voltage);
        UART_TX1(~0x33);
    }
    QEI_updateRPMRight();
    movingAverage_update(&ma_rpm, QEI_getRPMRight());
    return 0;
}

int testUART()
{

    UART_TX1(0x33);

    UART_TX1(~0x33);

    return 0;
}

int main()
{
    boot_setup();

    IO_LED1 = LEDOFF;
    IO_LED2 = LEDOFF;
    IO_LED3 = LEDOFF;
    IO_LED4 = LEDOFF;

    __delay_ms(500);

    
    movingAverage_init(&ma_rpm, 20);

    timers_initTimerInMS(1, 10);
    timers_registerTimer1Callback(&rpmTest);
    timers_startTimer(1);

    // SET_MOTOR_LEFT(2);
    // SET_MOTOR_RIGHT(2);

    IO_LED1 = LEDON;
    IO_LED2 = LEDON;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;

    IO_LED_FRONT = LEDON;
    IO_LED_BACK = LEDON;

    while (1) {}
    return 0;
}