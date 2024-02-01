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

/**
 *
 */
int main()
{
    setup();
    initTimer1InMS(10, streamPotentiometerValues);
    startTimer1();

    while (1)
    {
    }

    return 0;
}
