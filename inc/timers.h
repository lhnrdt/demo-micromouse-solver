/* Microchip Technology Inc. and its subsidiaries.  You may use this software
 * and any derivatives exclusively with Microchip products.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
 * TERMS.
 */

/*
 * File:
 * Author: Alexander Lenz
 * Comments:
 * Revision history:
 */

// This is a guard condition so that contents of this file are not included
// more than once.
#ifndef __TIMERS_H__
#define __TIMERS_H__

#include <stddef.h>
#include <xc.h> // include processor files - each processor file is guarded.

/**
 * Timer callback function
 * @return 0 if the timer should be stopped, 1 if it should continue
 */
typedef int (*TimerCallback)(void);

typedef struct TimerCallbackList
{
    TimerCallback *callbacks; // Dynamic array of callbacks
    size_t size;              // Number of registered callbacks
    size_t capacity;          // Current capacity of the array
} TimerCallbackList;

/**
 * Registers a callback function for Timer 1
 */
void timers_registerTimer1Callback(TimerCallback callback);

/**
 * Registers a callback function for Timer 2
 */
void timers_registerTimer2Callback(TimerCallback callback);

/**
 * Clears all registered callbacks for Timer 1
 */
void timers_clearTimer1Callbacks();

/**
 * Clears all registered callbacks for Timer 2
 */
void timers_clearTimer2Callbacks();

/**
 * Starts the global timekeeping in us
 */
void timers_startGlobalTimekeeping();

/**
 * Initializes Timer 1
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
void timers_initTimer1(unsigned int period, int prescaleBits);

/**
 * Initializes Timer 2
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
void timers_initTimer2(unsigned int period, int prescaleBits);

/**
 * Starts Timer
 */
void timers_startTimer(size_t timerNumber);

/**
 * Stops Timer
 */
void timers_stopTimer(size_t timerNumber);

/**
 * Initializes a timer with a time in milliseconds
 * @param timerNumber timer number
 * @param timeInMS    time in milliseconds
 * @param func        callback function
 */
void timers_initTimerInMS(size_t timerNumber, unsigned int timeInMS);

/**
 * Returns the time in microseconds since the program started
 **/
unsigned long timers_getTimeInUS();

#endif /* XC_HEADER_TEMPLATE_H */
