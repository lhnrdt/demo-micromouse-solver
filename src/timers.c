#include "timers.h"
#include "IO.h"
#include <stddef.h>
#include <xc.h>

// function pointers to timer callbacks

TimerCallback timers_timer1Callback = NULL;
TimerCallback timers_timer2Callback = NULL;

int timer1StopFlag = 0;
int timer2StopFlag = 0;

/**
 * Initializes Timer 1
 * @param period in ticks
 * @param prescaleBits 0b00: 1:1, 0b01: 1:8, 0b10: 1:64, 0b11: 1:256
 * @param func callback function
 */
void timers_initTimer1(unsigned int period, int prescaleBits, TimerCallback func)
{

    timers_timer1Callback = func;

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
void timers_initTimer2(unsigned int period, int prescaleBits, TimerCallback func)
{
    timers_timer2Callback = func;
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

void timers_init32bitTimer()
{
    T5CONbits.TON = 0;      // Ensure Timer 5 is in reset state
    T4CONbits.TON = 0;      // Ensure Timer 4 is in reset state
    T4CONbits.T32 = 1;      // Enable 32-bit mode
    T4CONbits.TCS = 0;      // Select internal FCY clock source
    T4CONbits.TGATE = 0;    // Gated time accumulation disabled
    T4CONbits.TCKPS = 0b00; // 1:1 prescaler
    TMR5 = 0x00;            // Clear timer register (msw)
    TMR4 = 0x00;            // Clear timer register (lsw)
    PR5 = 0x00002;          //  Load 32-bit period value (msw)
    PR4 = 0x0000;           //  Load 32-bit period value (lsw)

    IPC7bits.T5IP = 0x01; // Set Timer5 interrupt priority level to 1
    IFS1bits.T5IF = 0;    // Reset Timer5 interrupt flag
    IEC1bits.T5IE = 1;    // Enable Timer5 interrupt

    T4CONbits.TON = 1; // Start 32-bit Timer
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
    if (timers_timer1Callback && !timer1StopFlag)
        timer1StopFlag = timers_timer1Callback();
    else
        T1CONbits.TON = 0;
}

void __attribute__((__interrupt__, auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0; // reset Timer 2 interrupt flag
    if (timers_timer2Callback && !timer2StopFlag)
        timer1StopFlag = timers_timer2Callback();
    else
        T2CONbits.TON = 0;
}

/**
 * Initializes Timer with a period in milliseconds
 * Sets the prescaler to the best possible value
 */
void timers_initTimerInMS(size_t timerNumber, unsigned int timeInMS, TimerCallback func)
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
        timers_initTimer1(period, prescaleBits, func);
        break;
    case 2:
        timers_initTimer2(period, prescaleBits, func);
        break;

    default:
        break;
    }
}

// TODO: Implement a function that returns the time in microseconds since the program started
unsigned long timers_getTimeInUS()
{
    return TMR2 * 37.5;
}