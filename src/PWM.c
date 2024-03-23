
#include "PWM.h"
#include <stddef.h>
#include <stdint.h>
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

    // disable PWM driver
    PWM1CON1bits.PEN1H = 0;
    PWM1CON1bits.PEN2H = 0;
    PWM1CON1bits.PEN3H = 0;
    PWM1CON1bits.PEN1L = 0;
    PWM1CON1bits.PEN2L = 0;
    PWM1CON1bits.PEN3L = 0;

    // Switch off PWM generator
    P1TCONbits.PTEN = 0;

    P1DC1 = 0; // to get 100% DC, you need to write twice the PER Value (2*26666)
    P1DC2 = 0;
    P1DC3 = 0;
}

/**
 * Sets the duty cycle of the PWM1H1 output
 *
 */
void PWM_setDC(size_t channel, float dutyCycle)
{
    // clamp the value to 0.0 - 1.0
    if (dutyCycle > 1.0) dutyCycle = 1.0;
    if (dutyCycle < 0.0) dutyCycle = 0.0;
    P1TCONbits.PTEN = 1; // Switch on PWM generator

    dutyCycle = 1 - dutyCycle; // invert duty cycle, because we are using high side PWM

    switch (channel)
    {
    case 1:
        PWM1CON1bits.PEN1H = 1;
        P1DC1 = dutyCycle * PWM_MAX;
        break;
    case 2:
        PWM1CON1bits.PEN2H = 1;
        P1DC2 = dutyCycle * PWM_MAX;
        break;
    case 3:
        PWM1CON1bits.PEN3H = 1;
        P1DC3 = dutyCycle * PWM_MAX;
        break;
    default:
        break;
    }
}

void PWM_disable(size_t channel)
{
    P1TCONbits.PTEN = 0; // Switch off PWM generator
    switch (channel)
    {
    case 1:
        PWM1CON1bits.PEN1H = 0;
        break;
    case 2:
        PWM1CON1bits.PEN2H = 0;
        break;
    case 3:
        PWM1CON1bits.PEN3H = 0;
        break;
    default:
        break;
    }
}

void PWM_disableAll()
{
    P1TCONbits.PTEN = 0; // Switch off PWM generator
    PWM1CON1bits.PEN1H = 0;
    PWM1CON1bits.PEN2H = 0;
    PWM1CON1bits.PEN3H = 0;
}
