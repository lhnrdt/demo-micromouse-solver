
#include <stddef.h>
#include <stdlib.h>
#include <xc.h>

#include "IO.h"
#include "UART.h"
#include "callbackList.h"
#include "config.h"
#include "timers.h"

volatile int minutesSinceStart = 0;

int timer1StopFlag = 0;
int timer2StopFlag = 0;

// Timer callback lists
CallbackList timer1Callbacks = {0};
CallbackList timer2Callbacks = {0};

void timers_registerTimer1Callback(TimerCallback callback)
{
    if (timer1Callbacks.callbacks == NULL)
    {
        callbackList_init(&timer1Callbacks);
    }
    callbackList_append(&timer1Callbacks, callback);
}

void timers_registerTimer2Callback(TimerCallback callback)
{
    if (timer2Callbacks.callbacks == NULL)
    {
        callbackList_init(&timer2Callbacks);
    }
    callbackList_append(&timer2Callbacks, callback);
}

void timers_clearTimer1Callbacks()
{
    callbackList_free(&timer1Callbacks);
}

void timers_clearTimer2Callbacks()
{
    callbackList_free(&timer2Callbacks);
}

/**
 * Initializes Timer 1
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
void timers_initTimer1(unsigned int period, int prescaleBits)
{
    callbackList_init(&timer1Callbacks);
    T1CON = 0; // ensure Timer 1 is in reset state
    T1CONbits.TCKPS = prescaleBits;
    T1CONbits.TCS = 0;   // select internal FCY clock source
    T1CONbits.TGATE = 0; // gated time accumulation disabled
    T1CONbits.TSYNC = 0;
    TMR1 = 0x00;          // Clear timer register
    PR1 = period;         // set Timer 1 period register ()
    IFS0bits.T1IF = 0;    // reset Timer 1 interrupt flag
    IPC0bits.T1IP = 0x02; // set Timer1 interrupt priority level to 4
    IEC0bits.T1IE = 1;    // enable Timer 1 interrupt
    T1CONbits.TON = 0;    // leave timer disabled initially

    timer1StopFlag = 0;
}

/**
 * Initializes Timer 2
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
void timers_initTimer2(unsigned int period, int prescaleBits)
{
    callbackList_init(&timer2Callbacks);
    T2CON = 0; // ensure Timer 1 is in reset state

    TMR2 = 0;
    PR2 = period;                   // set Timer 2 period register ()
    T2CONbits.TCKPS = prescaleBits; // FCY divide by 64: tick = 2.4us (Tcycle=37.5ns)
    T2CONbits.TCS = 0;              // select internal FCY clock source
    T2CONbits.TGATE = 0;            // gated time accumulation disabled
    IFS0bits.T2IF = 0;              // reset Timer 2 interrupt flag
    IPC1bits.T2IP = 5;              // set Timer2 interrupt priority level to 5
    IEC0bits.T2IE = 1;              // enable Timer 2 interrupt
    T2CONbits.TON = 0;              // leave timer disabled initially

    timer2StopFlag = 0;
}

/**
 * Starts the global timer, timer 4 and 5 are combined to form a 32-bit timer
 */
void timers_startGlobalTimekeeping()
{
    T5CONbits.TON = 0;   // Ensure Timer 5 is in reset state
    T4CONbits.TON = 0;   // Ensure Timer 4 is in reset state
    T4CONbits.T32 = 1;   // Enable 32-bit mode
    T4CONbits.TCS = 0;   // Select internal FCY clock source
    T4CONbits.TGATE = 0; // Gated time accumulation disabled

    /*
     * Timer values are calculated as follows:
     * - We assume to be running at 40 MIPS, so the timer increments every 200ns with a 1:8 prescaler
     * - We want to count for one minute, so we need to set the period register to 60,000,000 * 5 = 300,000,000 counts per minute
     * - The period register is 32 bits, so we need to split the value into two 16-bit registers (PR5 and PR4)
     * - Interrupt is raised every 60s so we fit the period into 32 bits
     */
    T4CONbits.TCKPS = 0b01;   // 1:8 prescaler (timer increments every 8 instruction cycles = every 0.2us)
    TMR5 = 0x00;              // Clear timer register (msw)
    TMR4 = 0x00;              // Clear timer register (lsw)
    PR5 = 0b0001000111100001; //  Load 32-bit period value (msw)
    PR4 = 0b1010001100000000; //  Load 32-bit period value (lsw)

    IPC7bits.T5IP = 0x01; // Set Timer5 interrupt priority level to 1
    IFS1bits.T5IF = 0;    // Reset Timer5 interrupt flag
    IEC1bits.T5IE = 1;    // Enable Timer5 interrupt

    T4CONbits.TON = 1; // Start 32-bit Timer
}

// 32-bit Timer5 interrupt service routine
void __attribute__((__interrupt__, auto_psv)) _T5Interrupt(void)
{
    IFS1bits.T5IF = 0; // reset Timer 1 interrupt flag
    minutesSinceStart++;
}

/**
 * Returns the time in microseconds since the program started
 **/
unsigned long timers_getTimeInUS()
{
    // the value of the 32-bit timer is incremented every 200ns

    // the order of the following two lines is important (dont change it!)
    unsigned long lsw = TMR4;    // store in 32bit variable to make room for shifting (triggers TMR5 to be copied to TMR5HLD)
    unsigned long msw = TMR5HLD; // store in 32bit variable to make room for shifting

    unsigned long usSinceFullMinute = (msw << 16 | lsw) / 5;
    // 60e6us per minute
    return minutesSinceStart * 60e6 + usSinceFullMinute;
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
    default:
        return; // Invalid timer number
    }
}

void __attribute__((__interrupt__, auto_psv)) _T1Interrupt(void)
{
    IFS0bits.T1IF = 0; // reset Timer 1 interrupt flag

    if (!timer1StopFlag)
        timer1StopFlag = callbackList_executeAll(&timer1Callbacks);
    else
        T1CONbits.TON = 0;
}

void __attribute__((__interrupt__, auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0; // reset Timer 2 interrupt flag

    if (!timer2StopFlag)
        timer2StopFlag = callbackList_executeAll(&timer2Callbacks);
    else
        T2CONbits.TON = 0;
}

/**
 * Initializes Timer with a period in milliseconds
 * Sets the prescaler to the best possible value
 */
void timers_initTimerInMS(size_t timerNumber, unsigned int timeInMS)
{

    if (timeInMS < 1 || timeInMS > 629) return;

    unsigned int period = 0;
    int prescaleBits = 0;

    if (timeInMS > 157)
    {
        period = 1e6 * timeInMS / (37.5 * 256);
        prescaleBits = 0b11;
    }
    else if (timeInMS > 19)
    {
        period = 1e6 * timeInMS / (37.5 * 64);
        prescaleBits = 0b10;
    }
    else if (timeInMS > 2)
    {
        period = 1e6 * timeInMS / (37.5 * 8);
        prescaleBits = 0b01;
    }
    else
    {
        period = 1e6 * timeInMS / 37.5;
        prescaleBits = 0b00;
    }

    switch (timerNumber)
    {
    case 1:
        timers_initTimer1(period, prescaleBits);
        break;
    case 2:
        timers_initTimer2(period, prescaleBits);
        break;

    default:
        break;
    }
}