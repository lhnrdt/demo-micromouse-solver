#include "timers.h"
#include "IO.h"
#include <stddef.h>

// function pointers to timer callbacks
int (*timer1Callback)(void);
int (*timer2Callback)(void);

int timer1StopFlag = 0;
int timer2StopFlag = 0;

/**
 * Initializes Timer 1
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
void timers_initTimer1(unsigned int period, int prescaleBits, int (*func)(void))
{

    timer1Callback = func;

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
void timers_initTimer1(unsigned int period, int prescaleBits, int (*func)(void))
{
    timer2Callback = func;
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

void timers_startTimer1(void)
{
    T1CONbits.TON = 1;
}

void timers_startTimer2(void)
{
    T2CONbits.TON = 1; //
}

void __attribute__((__interrupt__, auto_psv)) _T1Interrupt(void)
{
    IFS0bits.T1IF = 0; // reset Timer 1 interrupt flag
    if (timer1Callback && !timer1StopFlag)
    {
        timer1StopFlag = timer1Callback();
    }
    else
    {
        T1CONbits.TON = 0;
    }
} //

void __attribute__((__interrupt__, auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0; // reset Timer 2 interrupt flag
    if (timer2Callback && !timer2StopFlag)
    {
        timer1StopFlag = timer2Callback();
    }
    else
    {
        T2CONbits.TON = 0;
    }
} //

/**
 * Initializes Timer 1 with a period in milliseconds
 * Sets the prescaler to the best possible value
 */
int timers_initTimer1InMS(unsigned int timeInMS, int (*func)(void))
{
    // MIN:   1ms
    // MAX: 629ms

    if (timeInMS < 1 || timeInMS > 629)
    {
        return -1; // Return an error code
    }

    if (timeInMS > 157)
    {
        timers_initTimer1(1e6 * timeInMS / (37.5 * 256), 0b11, func);
    }
    else if (timeInMS > 19)
    {
        timers_initTimer1(1e6 * timeInMS / (37.5 * 64), 0b10, func);
    }
    else if (timeInMS > 2)
    {
        timers_initTimer1(1e6 * timeInMS / (37.5 * 8), 0b01, func);
    }
    else
    {
        timers_initTimer1(1e6 * timeInMS / 37.5, 0b00, func);
    }

    return 0; // Return 0 to indicate success
}

int timers_initTimer2InMS(unsigned int timeInMS, int (*func)(void))
{
    // MIN:   1ms
    // MAX: 629ms

    if (timeInMS < 1 || timeInMS > 629)
    {
        return -1; // Return an error code
    }

    if (timeInMS > 157)
    {
        timers_initTimer1(1e6 * timeInMS / (37.5 * 256), 0b11, func);
    }
    else if (timeInMS > 19)
    {
        timers_initTimer1(1e6 * timeInMS / (37.5 * 64), 0b10, func);
    }
    else if (timeInMS > 2)
    {
        timers_initTimer1(1e6 * timeInMS / (37.5 * 8), 0b01, func);
    }
    else
    {
        timers_initTimer1(1e6 * timeInMS / 37.5, 0b00, func);
    }

    return 0; // Return 0 to indicate success
}