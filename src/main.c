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
#include "LEDcontrol.h"
#include "serialComms.h"
#include "serialProtocol.h"
#include "dma.h"
#include "sensors.h"
#include "myPWM.h"
#include "IOconfig.h"

char messageString[100];

void streamPotentiometerValues(void)
{
    uint8_t values[] = {
        (uint8_t)(TEST_SENSOR / 4065.0 * 255.0),
        sensor_to_distance_mm_poly4(TEST_SENSOR),
        sensor_to_distance_mm_poly5(TEST_SENSOR),
        sensor_to_distance_mm_log(TEST_SENSOR),
    };
    streamValueArray(values, 4);

    setDC1((float)TEST_SENSOR / 4095);
}

void setMotorVoltage(int8_t actuatorId, int8_t voltage)
{
    // Besides the actuator ID, the DC motors support 11-bit commands, which are transmitted over two bytes.
    // Therefore, sending a voltage command to a DC motor takes 3 bytes.

    tx_UART1(0b0000000);             // Actuator ID
    int8_t partOne = voltage & 0x7F; // The first 7 bits of the voltage
    int8_t partTwo = voltage >> 7;   // The last 4 bits of the voltage
    tx_UART1(0b0000000);
    tx_UART1(0b0000010);
}

void timerCallback(void)
{
    setMotorVoltage(0x00, 2);
}

/**
 *
 */
int main()
{
    setup();

    // delay for a bit
    LED4 = LEDON;
    for (int i = 0; i < 20000; i++)
        ;
    LED4 = LEDOFF;

    initTimer1InMS(100, timerCallback);
    startTimer1();

    while (1)
    {
    }

    return 0;
}
