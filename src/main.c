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

#include "DMA.h"
#include "IO.h"
#include "PID.h"
#include "PLL.h"
#include "PWM.h"
#include "QEI.h"
#include "UART.h"
#include "bluetooth.h"
#include "boot.h"
#include "config.h"
#include "configBits.h"
#include "globalTimer.h"
#include "motors.h"
#include "moveCommands.h"
#include "movement.h"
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
#include <xc.h>

CommandList commandList;

int SpinTest()
{
    if (movement_TurnClockwise(90) == 1)
    {
        __delay_ms(1500);
    }
    return 0;
}

int executeMoveCommands()
{
    static int i = 0;
    switch(i)
    {
    case 0:
        i += movement_forwardUntilSpacing(100.0, 0, 0);
        break;
    case 1:
        i += movement_waitInMS(500.0);
        break;
    case 2:
        i += movement_TurnClockwise(90);
        break;
    case 3:
        i += movement_waitInMS(500.0);
        break;
    case 4:
        i = 0;
        break;
    }
    return 0;
}

int moveForward();
int wait();

int turn()
{
    if (movement_TurnClockwise(90))
    {
        timers_registerTimerCallback(1, &moveForward);
        return 1;
    }
    return 0;
}
int wait(){
    if (movement_waitInMS(300.0))
    {
        timers_registerTimerCallback(1, &turn);
        return 1;
    }
    return 0;
}

int moveForward()
{
    if (movement_forwardUntilSpacing(50.0, 0, 0))
    {
        timers_registerTimerCallback(1, &turn);
        return 1;
    }
    return 0;
}

int sensorStream()
{
    // to start: ble-serial -d 40:84:32:50:91:0F -r 49535343-1e4d-4bd9-ba61-23c647249616 -w 49535343-8841-43f4-a8d4-ecbe34729bb3
    float x, y, theta;
    state_get(&x, &y, &theta);

    unsigned int intData[] = {
        leftSensor,
        diagonalLeftSensor,
        frontSensor,
        diagonalRightSensor,
        rightSensor,
    };
    long longData[] = {
        ENCODER_LEFT,
        ENCODER_RIGHT,
    };
    float floatData[] = {
        RPM_LEFT,
        RPM_RIGHT,
        hBridge_motor1Voltage,
        hBridge_motor2Voltage,
        motorLeftPID.setPoint,
        motorRightPID.setPoint,
        x,
        y,
        theta,
        offsetController.lastError,
        angleController.lastError,
    };

    UART_TX1(VISUALIZER_FRAME_START);
    UART_sendVisualizerPacket((uint8_t *)intData, sizeof(intData));
    UART_sendVisualizerPacket((uint8_t *)longData, sizeof(longData));
    UART_sendVisualizerPacket((uint8_t *)floatData, sizeof(floatData));
    UART_TX1(VISUALIZER_FRAME_END);
    return 0;
}

void initCommandList()
{
    moveCommands_init(&commandList);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 2, 2);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 500.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
}

void startProgram()
{

    SENSORS_ACTIVATE_DIAGONAL = SENSORON;
    SENSORS_ACTIVATE_ORTHOGONAL = SENSORON;

    initCommandList();

    __delay_ms(500);

    timers_initTimerInMS(1, 10);
    timers_registerTimerCallback(1, &executeMoveCommands);
    timers_startTimer(1);
}

int streamPosition()
{

    float x, y, theta;
    state_get(&x, &y, &theta);


    float floatData[] = {
        x,
        y,
        theta,
    };

    UART_TX1(VISUALIZER_FRAME_START);
    UART_sendVisualizerPacket((uint8_t *)floatData, sizeof(floatData));
    UART_TX1(VISUALIZER_FRAME_END);
    return 0;
}

void transmitMaze(void)
{
    // UART_TX1String("Hello World\n");
}

void toggleLED(unsigned int reg)
{
    IO_LED1 = !IO_LED1;
}

int main()
{
    boot_setup();
    // __delay_ms(100);

    SENSORS_ACTIVATE_DIAGONAL = SENSORON;
    SENSORS_ACTIVATE_ORTHOGONAL = SENSORON;

    IO_LED1 = LEDOFF;
    IO_LED2 = LEDOFF;
    IO_LED3 = LEDOFF;
    IO_LED4 = LEDOFF;

    IO_LED_FRONT = LEDON;

    switches_registerSW1Callback(&transmitMaze);

    timers_initTimerInMS(2, 5);
    timers_registerTimerCallback(2, &QEI_updateRPM);
    timers_registerTimerCallback(2, &state_update);
    timers_startTimer(2);

    // timers_initTimerInMS(3, 40);
    // timers_registerTimerCallback(3, &sensorStream);
    // timers_startTimer(3);

    UART_TX1String("New Program\n");

    world_init();
    world_floodFill(3, 3);
    UART_TX1World(world_maze);

    // set east wall of cell 0,0
    world_setWalls(3, 3, true, true, true, true);

    world_floodFill(3, 3);
    UART_TX1World(world_maze);

    __delay_ms(500);
    // while (1) {}

    return 0;
}