/*
 * File:   hBdrige.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef HBRIGDE_H
#define HBRIGDE_H
#include <xc.h>

#define HBRIDGE_VOLTAGE 9

#define HB_A_IN_1 LATAbits.LATA10 
#define HB_A_IN_2 LATAbits.LATA7 
#define HP_A_PWM 1 //PWM1H1

#define HB_B_IN_1 LATBbits.LATB12 
#define HB_B_IN_2 LATBbits.LATB11 
#define HP_B_PWM 3 //PWM1H3

#define HB_STB LATBbits.LATB13 

void hbridge_setup();
void hbridge_standby();

void hbridge_setMotor1(float voltage);
void hbridge_setMotor2(float voltage);


#endif    /* HBRIGDE_H */