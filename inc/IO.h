/*
 * File:   IO.h
 * Author: adamp
 *
 * Created on 13 December 2019, 09:38
 */

#ifndef IO_H
#define IO_H

// maps the pins to the LEDs
#define IO_LED4 LATBbits.LATB15
#define IO_LED5 LATBbits.LATB14
#define IO_LED6 LATBbits.LATB13
#define IO_LED7 LATBbits.LATB12

// maps the pins to the switches
#define IO_SW1 !PORTBbits.RB5

// defines the LED states
#define LEDON 0
#define LEDOFF 1

/**
 * Configures the inputs and outputs of the system.
 */
void IO_setup();

#endif /* IO_H */
