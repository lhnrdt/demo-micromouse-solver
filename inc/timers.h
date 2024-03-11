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
#ifndef TIMERS_H
#define TIMERS_H

#include <stddef.h>
#include <xc.h> // include processor files - each processor file is guarded.

/**
 * Timer callback function
 * @return 0 if the timer callback should be deleted, 1 if it should continue
 */
typedef int (*TimerCallback)(void);

/**
 * Registers a callback function for the Timer 
 * @param timerNumber timer number
 */
void timers_registerTimerCallback(size_t timerNumber, TimerCallback callback);

/**
 * Clears all registered callbacks for the Timer
 * @param timerNumber timer number
 */
void timers_clearTimerCallbacks(size_t timerNumber);

/**
 * Starts Timer
 * @param timerNumber timer number
 */
void timers_startTimer(size_t timerNumber);

/**
 * Stops Timer
 * @param timerNumber timer number
 */
void timers_stopTimer(size_t timerNumber);

/**
 * Initializes a timer with a time in milliseconds
 * @param timerNumber timer number
 * @param timeInMS    time in milliseconds
 * @param func        callback function
 */
void timers_initTimerInMS(size_t timerNumber, unsigned int timeInMS);

#endif /* XC_HEADER_TEMPLATE_H */
