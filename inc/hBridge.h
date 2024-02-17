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

/*
 * THESE ONLY EXIST ON the dsPIC33FJxxxMCx04 family
 * for now use different latches to make the code compile
 */
#define HB_A_IN_1 LATAbits.LATA4 // 804: LATAbits.LATA10
#define HB_A_IN_2 LATAbits.LATA3 // 804: LATAbits.LATA7
#define HP_A_PWM 1               // PWM1H1



#define HB_B_IN_1 LATBbits.LATB12
#define HB_B_IN_2 LATBbits.LATB11
#define HP_B_PWM 3 // PWM1H3
#define HB_STB LATBbits.LATB13

/**
 * @brief Sets up the h-bridge for controlling the motor.
 *
 * This function initializes the necessary pins and registers
 * to configure the h-bridge for motor control.
 */
void hbridge_setup();

/**
 * @brief Puts the h-bridge in standby mode.
 *
 * This function puts the h-bridge in standby mode, effectively
 * disabling the motors.
 */
void hbridge_standby();

/**
 * @brief Sets the voltage for motor 1.
 *
 * This function sets the voltage for motor 1 and sets the PWM duty cycle
 *
 * @param voltage The voltage for motor 1.
 */
void hbridge_setMotor1(float voltage);

/**
 * @brief Sets the voltage for motor 2.
 *
 * This function sets the voltage for motor 2 and sets the PWM duty cycle
 *
 * @param voltage The voltage for motor 2.
 */
void hbridge_setMotor2(float voltage);

#endif /* HBRIGDE_H */