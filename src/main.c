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

int rpmTest()
{
    static float voltage = 0.0;
    static float delta = 0.1;
    static int counter = 0;

    if (counter++ > 500)
    {
        counter = 0;
        voltage += delta;
        if (fabs(voltage) > MOTORS_MAX_V)
        {
            delta = -delta;
        }
        SET_MOTOR_RIGHT(voltage);
        // float rpm = QEI_getRPMLeft();

        IO_LED1 = !IO_LED1;
    }
    QEI_updateRPMRight();
    float rpm = QEI_getRPMRight();
    int8_t rpm_int = (int8_t)rpm;
    int8_t voltage_int = (int8_t)(voltage * 10);
    UART_TX1(0x33);
    UART_TX1(rpm_int);
    UART_TX1(voltage_int);
    UART_TX1(~0x33);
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

    // timers_initTimerInMS(1, 10);
    // timers_registerTimer1Callback(&rpmTest);
    // timers_startTimer(1);

    // SET_MOTOR_LEFT(2);
    // SET_MOTOR_RIGHT(2);

    IO_LED1 = LEDON;
    IO_LED2 = LEDON;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;

    IO_LED_FRONT = LEDON;
    IO_LED_BACK = LEDON;

    unsigned long timeStart = timers_getTimeInUS();
    __delay_us(100);
    unsigned long timeEnd = timers_getTimeInUS();
    unsigned long timeElapsed = timeEnd - timeStart - 23;

    UART_TX1Long((long)timeElapsed);

    while (1) {}
    return 0;
}