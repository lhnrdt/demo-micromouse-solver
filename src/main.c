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
#include "configBits.h"
#include "math.h"
#include "motors.h"
#include "timers.h"
#include "xc.h"
#include <libpic30.h>
#include <stdint.h>
#include <stdio.h>

#include "DMA.h"
#include "IO.h"
#include "PLL.h"
#include "QEI.h"
#include "UART.h"
#include "bluetooth.h"
#include "motors.h"
#include "PWM.h"
#include "sensors.h"
#include "DMA.h"
#include "movement.h"
#include "config.h"
#include "switches.h"
#include "stdbool.h"
#include "globalTimer.h"
#include "moveCommands.h"

CommandList commandList;

int SpinTest(){
    if (movement_TurnClockwise(90) == 1){
        __delay_ms(1500);
    }
    return 0;
}

int executeMoveCommands(){
    return moveCommands_executeAll(&commandList);
}

int sensorStream(){
    return 0;
}

void initCommandList(){
    moveCommands_init(&commandList);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 2, 2);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
    moveCommands_append(&commandList, MOVE_FORWARD, 100.0, 0, 0);
    moveCommands_append(&commandList, WAIT, 100.0, 0, 0);
    moveCommands_append(&commandList, TURN, 90.0, 0, 0);
}

void startProgram(){
    
    SENSORS_ACTIVATE_DIAGONAL = SENSORON;
    SENSORS_ACTIVATE_ORTHOGONAL = SENSORON;

    initCommandList();

    __delay_ms(500);

    timers_initTimerInMS(1, 10);
    timers_registerTimerCallback(1, &executeMoveCommands);
    timers_startTimer(1);
}




int main()
{
    boot_setup();
    __delay_ms(100);

    IO_LED1 = LEDOFF;
    IO_LED2 = LEDOFF;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;

    switches_registerSW1Callback(&startProgram);

    timers_initTimerInMS(2, 5);
    timers_registerTimerCallback(2, &QEI_updateRPM);
    timers_startTimer(2);
    
    // timers_initTimerInMS(3, 200);
    // timers_registerTimerCallback(3, &sensorStream);
    // timers_startTimer(3);

    while (1) {}

    return 0;
}