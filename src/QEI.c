#include "QEI.h"
#include "IO.h"
#include "motors.h"
#include "sensors.h"
#include <stddef.h>
#include <xc.h>

QEICallback QEI1Callback = NULL;

// Increased when encoder overflows 2^16
int overflowCount1 = 0;

void QEI_setup1(void)
{
    // QEI1 Control bits
    QEI1CONbits.CNTERR = 0;                            // reset counter error bit
    QEI1CONbits.QEISIDL = 0;                           // Continue in idle mode
    QEI1CONbits.UPDN = 1;                              // Position counter direction 1 = positive; 0 = negative
    QEI1CONbits.QEIM = QEI_XMODE == 4 ? 0b111 : 0b101; // Quadrature Encoder Interface enabled (x4 mode) with position counter reset by match
    QEI1CONbits.SWPAB = 0;                             // Channel A/B not swapped
    QEI1CONbits.PCDOUT = 0;                            // Position counter direction status output is disabled (normal I/O pin operation
    QEI1CONbits.POSRES = 0;                            // Position Counter Reset Enable bit

    IEC3bits.QEI1IE = 0; // Disable QEI1 interrupt

    // Filer Control Register
    DFLT1CONbits.QECK = 0b000; // 1:1 clock divide
    DFLT1CONbits.QEOUT = 0;    // Digital filter output is disabled

    // set overflow value to one rotation (16ppr * 33:1 * 4xMode)
    MAX1CNT = SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE;
}

void QEI_registerQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 1; // Enable QEI1 interrupt
    QEI1Callback = callback;
}

void QEI_removeQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 0; // Enable QEI1 interrupt
    QEI1Callback = NULL;
}

// TODO: handle overflow problem (max 181 wheel rotations)
int QEI_getAbsolteAngleDegrees1(void)
{
    float fracRotation = (float)POS1CNT / MAX1CNT;
    return overflowCount1 * 360 + fracRotation * 360;
}

// change notification interrupt service routine (triggered if SW1 changes)
void __attribute__((interrupt, no_auto_psv)) _QEI1Interrupt(void)
{

    if (POS1CNT < MAX1CNT / 2)
        overflowCount1++;
    else
        overflowCount1--;

    IFS3bits.QEI1IF = 0; // Clear QEI1 interrupt flag

    if (QEI1Callback != NULL)
    {
        QEI1Callback();
    }
}
