/*
 *
 * ________                      ______       _____
 * ___  __ \___________ ____________  /_________  /_
 * __  / / /  _ \_  __ `__ \  __ \_  __ \  __ \  __/
 * _  /_/ //  __/  / / / / / /_/ /  /_/ / /_/ / /_
 * /_____/ \___//_/ /_/ /_/\____//_.___/\____/\__/
 *
 *
 * File:   main.c
 *
 */

#include "DMA.h"
#include "IO.h"
#include "PID.h"
#include "PLL.h"
#include "PWM.h"
#include "QEI.h"
#include "UART.h"
#include "boot.h"
#include "config/config.h"
#include "config/configBits.h"
#include "globalTimer.h"
#include "motors.h"
#include "moveCommands.h"
#include "movement.h"
#include "navigation.h"
#include "protocol.h"
#include "sensors.h"
#include "state.h"
#include "switches.h"
#include "timers.h"
#include "world.h"

#include <libpic30.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xc.h>

CommandList *commandList;

int sensorStream()
{
    // to start: ble-serial -d 40:84:32:50:91:0F -r 49535343-1e4d-4bd9-ba61-23c647249616 -w 49535343-8841-43f4-a8d4-ecbe34729bb3
    float x, y, theta;
    state_get(&x, &y, &theta);

    float floatData[] = {
        x,
        y,
        theta,
        RPM_LEFT,
        RPM_RIGHT,
        motorLeftPID.setPoint,
        motorRightPID.setPoint,
    };
    uint8_t intData[] = {
        SENSOR_LEFT,
        SENSOR_FRONT,
        SENSOR_RIGHT,
    };

    UART_TX1(FRAME_MARKER);
    UART_TX1(VISUALIZER_FRAME_START);
    UART_sendVisualizerPacket((uint8_t *)floatData, sizeof(floatData));
    UART_sendVisualizerPacket((uint8_t *)intData, sizeof(intData));
    UART_TX1(FRAME_END_MARKER);
    return 0;
}

void reset(int argc, char *argv[])
{
    boot_reset();
}

void startProgram(int argc, char *argv[])
{

    IO_LED_RED = LEDOFF;

    float rpm;
    int waitMS;

    if (argc > 1)
    {
        rpm = atof(argv[1]);
        waitMS = atoi(argv[2]);
    }
    else
    {
        rpm = 80.0;
        waitMS = 400;
    }
    navigation_startNavigationLoop(rpm, waitMS);
}

void startProgramCallback()
{
    __delay_ms(500);
    startProgram(1, (char *[]){"start", "40.0", 500});
}

void toggleLED(int argc, char *argv[])
{
    bool on = strcmp(argv[2], "on") == 0;
    char *color = argv[1];
    if (strcmp(color, "red") == 0)
        IO_LED_RED = on ? LEDON : LEDOFF;
    else if (strcmp(color, "green") == 0)
        IO_LED_GREEN = on ? LEDON : LEDOFF;
    else if (strcmp(color, "amber") == 0)
        IO_LED_AMBER = on ? LEDON : LEDOFF;
    else if (strcmp(color, "yellow") == 0)
        IO_LED_YELLOW = on ? LEDON : LEDOFF;
    else
        UART_TX1String("Invalid color\n");
}

void sensorStreamManager(int argc, char *argv[])
{
    bool start = strcmp(argv[1], "start") == 0;
    if (start)
        timers_startTimer(3);
    else
        timers_stopTimer(3);
}

float lastRPMLeft = 0;

int RPMTest()
{
    motors_driveLeft(lastRPMLeft);
    return 0;
}
void startRPMTest(int argc, char *argv[])
{
    lastRPMLeft = atof(argv[1]);
    timers_initTimerInMS(1, 5);
    timers_registerTimerCallback(1, &RPMTest);
    timers_startTimer(1);
}

void setTestRPM(int argc, char *argv[])
{
    lastRPMLeft = atof(argv[1]);
}

void test(void)
{
    IO_LED_AMBER = !IO_LED_AMBER;
    // sensorStream();
}

int main()
{

    uint8_t distance = sensors_adc_to_distance_mm(2500);
    uint8_t distance1 = sensors_adc_to_distance_mm(2000);
    uint8_t distance2 = sensors_adc_to_distance_mm(1500);
    uint8_t distance3 = sensors_adc_to_distance_mm(1000);
    uint8_t distance4 = sensors_adc_to_distance_mm(500);
    uint8_t distance5 = sensors_adc_to_distance_mm(0);
    uint8_t distance6 = sensors_adc_to_distance_mm(4000);
    

    boot_setup();

    // register protocol commands
    protocol_registerCommand("led", &toggleLED);
    protocol_registerCommand("start", &startProgram);
    protocol_registerCommand("sensorstream", &sensorStreamManager);
    protocol_registerCommand("reset", &reset);
    protocol_registerCommand("testrpm", &startRPMTest);
    protocol_registerCommand("settestrpm", &setTestRPM);

    IO_LED_AMBER = LEDON;
    IO_LED_GREEN = LEDON;
    IO_LED_YELLOW = LEDON;
    IO_LED_RED = LEDON;

    switches_registerSW1Callback(&startProgramCallback);
    // switches_registerSW1Callback(&test);

    timers_initTimerInMS(2, 5);
    timers_registerTimerCallback(2, &QEI_updateRPM);
    timers_registerTimerCallback(2, &state_update);
    timers_startTimer(2);

    timers_initTimerInMS(3, UART_SENSOR_STREAM_INTERVAL_MS);
    timers_registerTimerCallback(3, &sensorStream);

    // PWM_setDC(&HB_A_PWM, 0.3);

    while (1) {}

    return 0;
}