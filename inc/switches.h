/* 
 * File:   switches.h
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:05 PM
 */

#ifndef SWITCHES_H
#define	SWITCHES_H

/**
 * Debounces the SW1 switch and calls the callback function when the switch is
 * pressed.
*/
void debounceSW1(void (*callback)(void));

#endif	/* SWITCHES_H */

