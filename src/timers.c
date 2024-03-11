
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <xc.h>

#include "IO.h"
#include "UART.h"
#include "callbackList.h"
#include "config.h"
#include "timers.h"
#include "PLL.h"

int timer1StopFlag = 0;
int timer2StopFlag = 0;

// Timer callback lists
CallbackList timer1Callbacks = {0};
CallbackList timer2Callbacks = {0};
CallbackList timer3Callbacks = {0};

static void initTimer1(unsigned int period, int prescaleBits)
{
    callbackList_init(&timer1Callbacks);
    T1CON = 0; // ensure Timer 1 is in reset state
    T1CONbits.TCKPS = prescaleBits;
    T1CONbits.TCS = 0;   // select internal FCY clock source
    T1CONbits.TGATE = 0; // gated time accumulation disabled
    T1CONbits.TSYNC = 0;
    TMR1 = 0x00;                     // Clear timer register
    PR1 = period;                    // set Timer 1 period register ()
    IFS0bits.T1IF = 0;               // reset Timer 1 interrupt flag
    IPC0bits.T1IP = TIMER1_PRIORITY; // set Timer1 interrupt priority level to 4
    IEC0bits.T1IE = 1;               // enable Timer 1 interrupt
    T1CONbits.TON = 0;               // leave timer disabled initially
}

/**
 * Initializes Timer 2
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
static void initTimer2(unsigned int period, int prescaleBits)
{
    callbackList_init(&timer2Callbacks);
    T2CON = 0; // ensure Timer 2 is in reset state
    T2CONbits.TCKPS = prescaleBits;
    T2CONbits.TCS = 0;   // select internal FCY clock source
    T2CONbits.TGATE = 0; // gated time accumulation disabled
    TMR2 = 0;                        // Clear timer register
    PR2 = period;                    // set Timer 2 period register ()
    IFS0bits.T2IF = 0;               // reset Timer 2 interrupt flag
    IPC1bits.T2IP = TIMER2_PRIORITY; // set Timer2 interrupt priority level to 5
    IEC0bits.T2IE = 1;               // enable Timer 2 interrupt
    T2CONbits.TON = 0;               // leave timer disabled initially
}

/**
 * Initializes Timer 3
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
static void initTimer3(unsigned int period, int prescaleBits)
{
    callbackList_init(&timer3Callbacks);
    T3CON = 0; // ensure Timer 3 is in reset state
    T3CONbits.TCKPS = prescaleBits;
    T3CONbits.TCS = 0;   // select internal FCY clock source
    T3CONbits.TGATE = 0; // gated time accumulation disabled
    TMR3 = 0x00;                     // Clear timer register
    PR3 = period;                    // set Timer 1 period register ()
    IFS0bits.T3IF = 0;               // reset Timer 1 interrupt flag
    IPC2bits.T3IP = TIMER3_PRIORITY; // set Timer1 interrupt priority level to 4
    IEC0bits.T3IE = 1;               // enable Timer 1 interrupt
    T3CONbits.TON = 0;               // leave timer disabled initially
}

void timers_registerTimerCallback(size_t timerNumber, TimerCallback callback)
{
    switch (timerNumber)
    {
    case 1:
        if (timer1Callbacks.callbacks == NULL)
        {
            callbackList_init(&timer1Callbacks);
        }
        callbackList_append(&timer1Callbacks, callback);
        break;
    case 2:
        if (timer2Callbacks.callbacks == NULL)
        {
            callbackList_init(&timer2Callbacks);
        }
        callbackList_append(&timer2Callbacks, callback);
        break;
    case 3:
        if (timer3Callbacks.callbacks == NULL)
        {
            callbackList_init(&timer3Callbacks);
        }
        callbackList_append(&timer3Callbacks, callback);
        break;
    default:
        return; // Invalid timer number
    }
}

void timers_clearTimerCallbacks(size_t timerNumber)
{
    switch (timerNumber)
    {
    case 1:
        callbackList_free(&timer1Callbacks);
        break;
    case 2:
        callbackList_free(&timer2Callbacks);
        break;
    case 3:
        callbackList_free(&timer3Callbacks);
        break;
    default:
        return; // Invalid timer number
    }
}

void timers_startTimer(size_t timerNumber)
{
    switch (timerNumber)
    {
    case 1:
        T1CONbits.TON = 1;
        break;
    case 2:
        T2CONbits.TON = 1;
        break;
    case 3:
        T3CONbits.TON = 1;
        break;      
    default:
        return; // Invalid timer number
    }
}

void timers_stopTimer(size_t timerNumber)
{
    switch (timerNumber)
    {
    case 1:
        T1CONbits.TON = 0;
        break;
    case 2:
        T2CONbits.TON = 0;
        break;
    case 3:
        T3CONbits.TON = 0;
        break;
    default:
        return; // Invalid timer number
    }
}

void timers_initTimerInMS(size_t timerNumber, unsigned int timeInMS)
{
    static int8_t prescaleBitsArray[4] = {0b00, 0b01, 0b10, 0b11};
    static int prescaleValues[4] = {1, 8, 64, 256};
    unsigned int maxTimeInMS = (long)0xFFFF * TCY * prescaleValues[3] * 1e-6;
    if (timeInMS < 1 || timeInMS > maxTimeInMS) return;

    unsigned long period = 0;
    int prescaleBits = 0;
    
    for (int i = 0; i < 4; i++)
    {
        period = 1e6 * timeInMS / (TCY * prescaleValues[i]);
        if (period < (long)0xFFFF)
        {
            prescaleBits = prescaleBitsArray[i];
            break;
        }
    }

    switch (timerNumber)
    {
    case 1:
        initTimer1(period, prescaleBits);
        break;
    case 2:
        initTimer2(period, prescaleBits);
        break;
    case 3:
        initTimer3(period, prescaleBits);
        break;
    default:
        break;
    }
}

void __attribute__((__interrupt__, auto_psv)) _T1Interrupt(void)
{
    IFS0bits.T1IF = 0; // reset Timer 1 interrupt flag
    T1CONbits.TON = !callbackList_executeAll(&timer1Callbacks);
}

void __attribute__((__interrupt__, auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0; // reset Timer 2 interrupt flag
    T2CONbits.TON = !callbackList_executeAll(&timer2Callbacks);
}

void __attribute__((__interrupt__, auto_psv)) _T3Interrupt(void)
{
    IFS0bits.T3IF = 0; // reset Timer 2 interrupt flag
    T3CONbits.TON = !callbackList_executeAll(&timer3Callbacks);
}