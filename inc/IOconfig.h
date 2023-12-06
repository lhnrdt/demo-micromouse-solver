/* 
 * File:   IOconfig.h
 * Author: adamp
 *
 * Created on 13 December 2019, 09:38
 */

#ifndef IOCONFIG_H
#define	IOCONFIG_H

// maps the pins to the LEDs
#define LED4 LATBbits.LATB15
#define LED5 LATBbits.LATB14
#define LED6 LATBbits.LATB13
#define LED7 LATBbits.LATB12

// maps the pins to the switches
#define SW1 !PORTBbits.RB5

// defines the LED states
#define LEDON 0
#define LEDOFF 1

/**
 * Configures the inputs and outputs of the system.
 */
void setupIO();

#endif	/* IOCONFIG_H */

