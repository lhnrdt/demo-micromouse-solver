#include <stddef.h>
#include <stdlib.h>
#include <xc.h>

#include "IO.h"
#include "UART.h"
#include "callbackList.h"
#include "config.h"
#include "globalTimer.h"

volatile int minutesSinceStart = 0;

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

    IPC7bits.T5IP = TIMER_GLOBAL_PRIORITY; // Set Timer5 interrupt priority level to 1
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
    T1CONbits.TON = !callbackList_executeAll(&timer1Callbacks);
}

void __attribute__((__interrupt__, auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0; // reset Timer 2 interrupt flag
    T2CONbits.TON = !callbackList_executeAll(&timer2Callbacks);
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