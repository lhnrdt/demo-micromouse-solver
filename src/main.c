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
#include "myPWM.h"
#include "IOconfig.h"
#include "switches.h"
#include "motorControls.h"

#define FCY 7372800UL // Instruction cycle frequency, 7.3728MHz - required for __delayXXX() to work
#include <libpic30.h>

void switchPressed(void)
{
    // every time the switch is pressed execute the next command
    static int command = 0;
    switch (command)
    {
    case 0:
        requestEnableAllSensors(1);
        requestEnableSend(1);
        break;
    case 1:
        setMotorVoltage(0, 0.5);
        setMotorVoltage(1, 0.5);
        break;
    case 2:
        setMotorVoltage(0, 0);
        setMotorVoltage(1, 0);
        break;
    case 3:
        setMotorVoltage(0, -0.5);
        setMotorVoltage(1, -0.5);
        break;
    case 4:
        requestEnableAllSensors(0);
        requestEnableSend(0);
        break;
    }
    command = (command + 1) % 4;
}

void toggleLED6(void)
{
    LED6 = !LED6;
}

void echoBuffer(int8_t byte)
{
    txUART1(byte);
}

/**
 *
 */
int main()
{
    setup();
    registerSW1Callback(&switchPressed);

    registerUART1RxCallback(&echoBuffer);

    while (1)
    {
    }

    return 0;
}
