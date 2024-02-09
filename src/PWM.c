
#include "PWM.h"
#include <xc.h>
void PWM_setup()
{
    /* PWM1H1 *, configured to 1kHz, based on fcyc = 26.666 MIPS, Tcycle=37.5nsec/
     * 1ms/37.5nsec = 26666.666 ==> 26666 (fits in 15 bits)
     * of course, we could use a pre-scaler and end up somewhere else
     */
    P1TCONbits.PTEN = 0;      // Switch off PWM generator
    P1TCONbits.PTCKPS = 0b00; // Sets prescaler, available are 1(00),4(01),16(10) or 64(11)
    P1TPER = PWM_MAX / 2;     // 15 bit register
    PWM1CON1bits.PMOD1 = 1;   // set PWM unit 1 to independent mode

    PWM1CON1bits.PEN1H = 1; // enable  PWM driver PWM1H1
    PWM1CON1bits.PEN2H = 0; // disable PWM driver
    PWM1CON1bits.PEN3H = 0; // disable PWM driver
    PWM1CON1bits.PEN1L = 0; // disable PWM driver
    PWM1CON1bits.PEN2L = 0; // disable PWM driver
    PWM1CON1bits.PEN3L = 0; // disable PWM driver

    P1TCONbits.PTEN = 1; // Switch on PWM generator
    P1DC1 = 0;           // to get 100% DC, you need to write twice the PER Value (2*26666)
    P1DC2 = 0;
    P1DC3 = 0;
}

/**
 * Sets the duty cycle of the PWM1H1 output
 *
 */
void PWM_setDC1(float dutyCycleInPercent)
{
    if (dutyCycleInPercent > 1.0) dutyCycleInPercent = 1.0;
    if (dutyCycleInPercent < 0.0) dutyCycleInPercent = 0.0;
    P1DC1 = dutyCycleInPercent * PWM_MAX;
}