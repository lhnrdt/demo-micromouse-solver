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
#include "config.h"
#include "configBits.h"
#include "xc.h"
#include <libpic30.h>
#include <stdio.h>
#include "math.h"
#include "timers.h"
#include "motors.h"

int toggleLED()
{
    static float voltage = 0.0;
    static float delta = 0.1;
    voltage += delta;
    if (fabs(voltage) > MOTORS_MAX_V) {
        delta = -delta;
    }
    SET_MOTOR_LEFT(voltage);
    IO_LED1 = !IO_LED1;
    return 0;
}

int main()
{
    boot_setup();

    // timers_initTimerInMS(1, 500);
    // timers_registerTimer1Callback(&toggleLED);
    // timers_startTimer(1);

    SET_MOTOR_LEFT(-6.0);

    IO_LED1 = LEDON;
    IO_LED2 = LEDON;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;

    IO_LED_FRONT = LEDON;
    IO_LED_BACK = LEDON;

    while (1) {}
    return 0;
}