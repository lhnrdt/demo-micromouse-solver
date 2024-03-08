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
#include "motors.h"
#include "PWM.h"
#include "sensors.h"
#include "DMA.h"
#include "movement.h"
#include "config.h"


int rpmTest()
{
    // create flaot array with 10 elements for desired RPM
    static float desiredRPM[6] = {50.0, 150.0, 50.0, -50.0, -150.0, -50.0};
    static int index = 0;
    static int counter = 0;
    counter++;
    if (counter == 500)
    {
        counter = 0;
        index++;
        if (index == 6)
        {
            index = 0;
        }
    }
    motors_driveLeft(desiredRPM[index]);
    motors_driveRight(desiredRPM[index]);
    float rpm_left = QEI_getRPMLeft();
    float rpm_right = QEI_getRPMRight();
    float voltage_left = ((1.0 - (float)P1DC1 / PWM_MAX)) * HB_MOTOR_VOLTAGE;
    float voltage_right = ((1.0 - (float)P1DC3 / PWM_MAX)) * HB_MOTOR_VOLTAGE;
    UART_TX1(0x33);
    UART_TX1Float(rpm_left);
    UART_TX1Float(rpm_right);
    UART_TX1Float(desiredRPM[index]);
    UART_TX1Float(voltage_left);
    UART_TX1Float(voltage_right);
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

int moveForward()
{
    static int activate = 0;
    static float rpm = 100.0;
    if (IO_SW1 == 1){
        activate = 1;
        __delay_ms(1000);
    }
    if(activate == 1){
        movement_forward(rpm);
        if(SENSOR_FRONT < 80){
            motors_stop();
            return 1;
        }
    }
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
}

void startMoveForwardTest(){
    timers_initTimerInMS(1, 10);
    timers_initTimerInMS(2, 10);
    timers_registerTimer1Callback(&moveForward);
    timers_registerTimer2Callback(&updateRPM);
    timers_startTimer(1);
    timers_startTimer(2);


    SENSORS_ACTIVATE_DIAGONAL = SENSORON;
    SENSORS_ACTIVATE_ORTHOGONAL = SENSORON;
}
int sendSensorData()
{
    unsigned int posCount1 = POS1CNT;
    unsigned int posCount2 = POS2CNT;

    UART_TX1(0x33);
    UART_TX1(SENSOR_LEFT);
    UART_TX1(SENSOR_DIAG_LEFT);
    UART_TX1(SENSOR_FRONT);
    UART_TX1(SENSOR_DIAG_RIGHT);
    UART_TX1(SENSOR_RIGHT);
    UART_TX1UInt(posCount1);
    UART_TX1UInt(posCount2);
    UART_TX1Float(QEI_getRPMLeft());
    UART_TX1Float(QEI_getRPMRight());
    UART_TX1(~0x33);
    return 0;
}

void startSensorDataStream(){
    timers_initTimerInMS(1, 10);
    timers_registerTimer1Callback(&sendSensorData);
    timers_startTimer(1);
    timers_initTimerInMS(2, 50);
    timers_registerTimer2Callback(&updateRPM);
    timers_startTimer(2);
}

int main()
{
    boot_setup();
    __delay_ms(1000);


    IO_LED1 = LEDON;
    IO_LED2 = LEDON;
    IO_LED3 = LEDON;
    IO_LED4 = LEDON;
    
    startMoveForwardTest();
    

    while (1) {}
    return 0;
}