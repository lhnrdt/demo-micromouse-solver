#include "globalTimer.h"
#include "config/config.h"
#include <xc.h>

volatile int minutesSinceStart = 0;

/**
 * Starts the global timer, timer 4 and 5 are combined to form a 32-bit timer
 */
void globalTimer_startGlobalTimekeeping()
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
    IFS1bits.T5IF = 0;                     // Reset Timer5 interrupt flag
    IEC1bits.T5IE = 1;                     // Enable Timer5 interrupt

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
unsigned long globalTimer_getTimeInUS()
{
    // the value of the 32-bit timer is incremented every 200ns

    // the order of the following two lines is important (dont change it!)
    unsigned long lsw = TMR4;    // store in 32bit variable to make room for shifting (triggers TMR5 to be copied to TMR5HLD)
    unsigned long msw = TMR5HLD; // store in 32bit variable to make room for shifting

    unsigned long usSinceFullMinute = (msw << 16 | lsw) / 5;
    // 60e6us per minute
    return minutesSinceStart * 60e6 + usSinceFullMinute;
}
