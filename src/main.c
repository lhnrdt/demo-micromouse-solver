/*
 * File:   main.c
 * Author: Alexander Lenz
 *
 * Created on 27 Nov 2020, 09:36
 */

/// Include headers-------------------------------
#include "configBits.h"
#include "boot.h"
#include <stdio.h>
#include "xc.h"

#include "myTimers.h"
#include "serialComms.h"
#include "sensors.h"
#include "IOconfig.h"
#include "switches.h"
#include "motorControls.h"

#define FCY 26730000UL // Instruction cycle frequency, 7.3728MHz - required for __delayXXX() to work
#include <libpic30.h>

int waitingForSimulator = 1;

void stopWaitingForSimulator()
{
    waitingForSimulator = 0;
}

int checkObstacleFront()
{
    int frontSensorReading = peekSensorReading(2);
    if (ENABLE_ACK_SENSOR_READING)
    {
        txUART1AckSensorReading(2, frontSensorReading);

        int8_t byte0 = frontSensorReading & 0x000000ff;
        int8_t byte1 = frontSensorReading & 0x0000ff00;
        int8_t byte2 = frontSensorReading & 0x00ff0000;
        int8_t byte3 = frontSensorReading & 0xff000000;

        txUART1(byte3);
        txUART1(byte2);
        txUART1(byte1);
        txUART1(byte0);

        txUART1string("\0");
    }

    if (frontSensorReading < 1000 && frontSensorReading > 0)
    {
        if (ENABLE_ACK_SENSOR_READING)
            txUART1string("Obstacle detected, stopping.s..\n");
        LED7 = LEDON;
        setMotorVoltage(0, 0);
        setMotorVoltage(1, 0);
        return 1; // stop timer flag
    }

    return 0; // continue timer flag
}

/**
 *
 */
int main()
{
    setup();
    registerSW1Callback(&stopWaitingForSimulator);
    registerUART1RxCallback(&processSensorReadingFromUART);

    // wait for the simulator to be ready
    LED4 = LEDON;
    LED5 = LEDON;
    LED6 = LEDON;
    while (waitingForSimulator)
        ;

    // count down
    __delay_ms(500);
    LED4 = LEDOFF;
    __delay_ms(500);
    LED5 = LEDOFF;
    __delay_ms(500);
    LED6 = LEDOFF;
    __delay_ms(500);

    // start the sensors
    requestEnableAllSensors(1);
    requestEnableSend(1);
    
    initTimer1InMS(250, &checkObstacleFront);
    startTimer1();

    setMotorVoltage(0, 1);
    setMotorVoltage(1, 1);

    while (1)
    {
    }

    return 0;
}
