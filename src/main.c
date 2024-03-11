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

// int SpinTest(){
//     if (movement_TurnClockwise(90) == 1){
//         __delay_ms(1500);
//     }
//     return 0;
// }

// int RPMControl(){
//     static int counter = 0;
//     static int index = 0;

//     static float rpm_setpoints[6] = {50, 150, 50, -50, -150, -50};

//     if (counter == 500){
//         index++;
//         counter = 0;
//         if (index == 6){
//             index = 0;
//         }
//     }
//     counter++;
   
//    motors_driveLeft(rpm_setpoints[index]);

//     return 0;
// }
// int forwardUntilWall();

// int spin180(){
//     if (movement_TurnClockwise(180) == 1){
//         __delay_ms(500);
//         timers_registerTimer1Callback(&forwardUntilWall);
//         return 1;
//     }
//     return 0;
// }

// int forwardUntilWall(){
    
//     if (SENSOR_FRONT < 80){
//         motors_stop();
//         return 1;
//     }
//     return movement_forwardUntilSpacing(100, false, 2);
// }

// int sensorStream(){
//     static int counter = 0;
//     if (counter == 20){
//         counter = 0;
//         uint8_t data[5] = {SENSOR_LEFT, SENSOR_DIAG_LEFT, SENSOR_FRONT, SENSOR_DIAG_RIGHT, SENSOR_RIGHT};
//         bluetooth_writeVisualizerPacket(data, 5);
//         IO_LED3 = !IO_LED3;
//     }
//     counter++;
//     return 0;
// }

// int startProgram(){
    
//     SENSORS_ACTIVATE_DIAGONAL = SENSORON;
//     SENSORS_ACTIVATE_ORTHOGONAL = SENSORON;

//     __delay_ms(500);

//     timers_initTimerInMS(1, 10);
//     timers_registerTimer1Callback(&forwardUntilWall);
//     timers_registerTimer1Callback(&sensorStream);
//     timers_startTimer(1);
    
//     return 0;
// }

int sendUpdate(){
    static unsigned long lastTime = 0;
    unsigned long currentTime = globalTimer_getTimeInUS();
    
    IO_LED1 = !IO_LED1;

    unsigned long deltaTime = currentTime - lastTime;
    lastTime = currentTime;
    UART_TX1(0x33);
    UART_TX1ULong(deltaTime);
    UART_TX1(~0x33);
    return 0;
}


int main()
{
    boot_setup();
    __delay_ms(100);

    IO_LED1 = LEDOFF;
    IO_LED2 = LEDOFF;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;

    timers_initTimerInMS(3, 50);
    timers_registerTimerCallback(3, &sendUpdate);
    timers_startTimer(3);

    while (1) {}

    return 0;
}