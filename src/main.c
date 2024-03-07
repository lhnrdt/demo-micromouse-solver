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
#include "motors.h"
#include "PWM.h"
#include "sensors.h"
#include "DMA.h"


int rpmTest()
{
    // create flaot array with 10 elements for desired RPM
    static float desiredRPM[6] = {50.0, 150.0, 50.0, -50.0, -150.0, -50.0};
    static int index = 0;
    static int counter = 0;
    counter++;
    if (counter == 300)
    {
        counter = 0;
        index++;
        if (index == 6)
        {
            index = 0;
        }
    }

    motors_driveRight(desiredRPM[index]);
    float rpm = QEI_getRPMRight();
    float voltage = ((1.0 - (float)P1DC3 / PWM_MAX)) * HB_MOTOR_VOLTAGE;
    UART_TX1(0x33);
    UART_TX1Float(rpm);
    UART_TX1Float(desiredRPM[index]);
    UART_TX1Float(voltage);
    UART_TX1(~0x33);
    
    return 0;
}

int updateRPM()
{
    QEI_updateRPMLeft();
    QEI_updateRPMRight();
    return 0;
}

int testUART()
{

    UART_TX1(0x33);
    UART_TX1(~0x33);

    return 0;
}

int sensorTest()
{
    UART_TX1(0x33);
    UART_TX1(SENSOR_LEFT);
    UART_TX1(SENSOR_DIAG_LEFT);
    UART_TX1(SENSOR_FRONT);
    UART_TX1(SENSOR_DIAG_RIGHT);
    UART_TX1(SENSOR_RIGHT);
    UART_TX1(~0x33);
    return 0;
}

void startSensorTest(){
    timers_initTimerInMS(1, 10);
    timers_registerTimer1Callback(&sensorTest);
    timers_startTimer(1);
}

void startRPMTest(){
    timers_initTimerInMS(1, 10);
    timers_initTimerInMS(2, 10);
    timers_registerTimer1Callback(&rpmTest);
    timers_registerTimer2Callback(&updateRPM);
    timers_startTimer(1);
    timers_startTimer(2);
    
    SENSORS_ACTIVATE_DIAGONAL = SENSORON;
    SENSORS_ACTIVATE_ORTHOGONAL = SENSORON;
}

int main()
{
    boot_setup();
    __delay_ms(1000);

    IO_LED1 = LEDON;
    IO_LED2 = LEDON;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;
    
    startRPMTest();

    while (1) {}
    return 0;
}