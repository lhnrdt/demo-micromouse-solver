/**
 * @file interface.h
 */

#ifndef INTERFACE_H
#define INTERFACE_H

#include <xc.h>

/* Oscillator defines */
#define CRYSTAL_FREQUENCY_HZ 20000000UL // Crystal frequency (currently supports 7.3728Mhz, 16MHz and 20MHz) [Hz]

/* UART */
#define RP_U1_RX 7 // UART1 RX pin

/* Motors */
#define HB_A_PWM P1DC1 // left motor PWM source register
#define HB_B_PWM P1DC2 // right motor PWM source register

/* Quadrature Encoder */
#define RP_QEI2_A 24 // QEI2 A remappable pin number (RPx)
#define RP_QEI2_B 25 // QEI2 B remappable pin number (RPx)
#define RP_QEI1_A 20 // QEI1 A remappable pin number (RPx)
#define RP_QEI1_B 19 // QEI1 B remappable pin number (RPx)

/* LEDs */
#define IO_LED_RED LATBbits.LATB6    // Red LED Latch Register
#define IO_LED_YELLOW LATBbits.LATB5 // Yellow LED Latch Register
#define IO_LED_GREEN LATBbits.LATB10 // Green LED Latch Register
#define IO_LED_AMBER LATBbits.LATB11 // Amber LED Latch Register
#define LEDON 0                      // LED is on when the pin is low
#define LEDOFF 1                     // LED is off when the pin is high

/* Switch */
#define IO_SW1 PORTCbits.RC5 // SW1 port register

/* ADC */
#define ADC_CHANNEL_SELECT 0b0000000001110000

#endif /* INTERFACE_H */