#include "QEI.h"
#include "IO.h"
#include "motors.h"
#include "sensors.h"
#include <stddef.h>
#include <xc.h>

QEICallback QEI1Callback = NULL;
QEICallback QEI2Callback = NULL;

// Increased when encoder overflows 2^16
long fullRotations1 = 0;
long fullRotations2 = 0;


int lastMeasuredPosition1 = 0;
float lastMeasuredRPM1 = 0;
long lastMeasuredTime1 = 0;

int lastMeasuredPosition2 = 0;
float lastMeasuredRPM2 = 0;
long lastMeasuredTime2 = 0;

void QEI_setup(void)
{
    // QEI1 Control bits
    QEI1CONbits.CNTERR = 0;                            // reset counter error bit
    QEI1CONbits.QEISIDL = 0;                           // Continue in idle mode
    QEI1CONbits.UPDN = 1;                              // Position counter direction 1 = positive; 0 = negative
    QEI1CONbits.QEIM = QEI_XMODE == 4 ? 0b111 : 0b101; // Quadrature Encoder Interface enabled (x4 mode) with position counter reset by match
    QEI1CONbits.SWPAB = 0;                             // Channel A/B not swapped
    QEI1CONbits.PCDOUT = 0;                            // Position counter direction status output is disabled (normal I/O pin operation
    QEI1CONbits.POSRES = 0;                            // Position Counter Reset Enable bit

    DFLT1CONbits.QECK = 0b000;                         // 1:1 clock divide
    DFLT1CONbits.QEOUT = 0;                            // Digital filter output is disabled

    IEC3bits.QEI1IE = 0;                               // Disable QEI1 interrupt
    IFS3bits.QEI1IF = 0;                               // Clear QEI1 interrupt flag

    MAX1CNT = SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE; // set overflow value to one rotation (16ppr * 33:1 * 4xMode)

    // QEI2Control bits
    QEI2CONbits.CNTERR = 0;                            // reset counter error bit
    QEI2CONbits.QEISIDL = 0;                           // Continue in idle mode
    QEI2CONbits.UPDN = 1;                              // Position counter direction 1 = positive; 0 = negative
    QEI2CONbits.QEIM = QEI_XMODE == 4 ? 0b111 : 0b101; // Quadrature Encoder Interface enabled (x4 mode) with position counter reset by match
    QEI2CONbits.SWPAB = 0;                             // Channel A/B not swapped
    QEI2CONbits.PCDOUT = 0;                            // Position counter direction status output is disabled (normal I/O pin operation
    QEI2CONbits.POSRES = 0;                            // Position Counter Reset Enable bit

    DFLT2CONbits.QECK = 0b000;                         // 1:1 clock divide
    DFLT2CONbits.QEOUT = 0;                            // Digital filter output is disabled

    IEC3bits.QEI2IE = 0;                               // Disable QEI2 interrupt
    IFS3bits.QEI2IF = 0;                               // Clear QEI2 interrupt flag

    MAX2CNT = SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE; // set overflow value to one rotation (16ppr * 33:1 * 4xMode)
}

void QEI_registerQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 1; // Enable QEI1 interrupt
    QEI1Callback = callback;
}

void QEI_registerQEI2Callback(QEICallback callback)
{
    IEC3bits.QEI2IE = 1; // Enable QEI2 interrupt
    QEI2Callback = callback;
}

void QEI_removeQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 0; // Disable QEI1 interrupt
    QEI1Callback = NULL;
}

void QEI_removeQEI2Callback(QEICallback callback)
{
    IEC3bits.QEI2IE = 0; // Disable QEI2 interrupt
    QEI2Callback = NULL;
}

// TODO: handle overflow problem (max 181 wheel rotations)
int QEI_getAbsolteAngleDegrees1(void)
{
    float fracRotation = (float)POS1CNT / MAX1CNT;
    return fullRotations1 * 360 + fracRotation * 360;
}

int QEI_getAbsolteAngleDegrees2(void)
{
    float fracRotation = (float)POS2CNT / MAX2CNT;
    return fullRotations2 * 360 + fracRotation * 360;
}

// change notification interrupt service routine (triggered if SW1 changes)
void __attribute__((interrupt, no_auto_psv)) _QEI1Interrupt(void)
{

    if (POS1CNT < MAX1CNT / 2)
        fullRotations1++;
    else
        fullRotations1--;

    IFS3bits.QEI1IF = 0; // Clear QEI1 interrupt flag

    if (QEI1Callback != NULL)
    {
        QEI1Callback();
    }
}

void __attribute__((interrupt, no_auto_psv)) _QEI2Interrupt(void)
{

    if (POS2CNT < MAX2CNT / 2)
        fullRotations2++;
    else
        fullRotations2--;

    IFS3bits.QEI2IF = 0; // Clear QEI2 interrupt flag

    if (QEI2Callback != NULL)
    {
        QEI2Callback();
    }
}

int QEI_updateRPM1(void){
    int currentPosition = QEI_getAbsolteAngleDegrees1();
    long currentTime = timers_getTimeInMicroseconds();

    int deltaPosition = currentPosition - lastMeasuredPosition1;
    long deltaTime = currentTime - lastMeasuredTime1;

    lastMeasuredPosition1 = currentPosition;
    lastMeasuredTime1 = currentTime;

    lastMeasuredRPM1 = (float)positionChange / timeChange * 1000000 * 60 / 360;

    return 0;
}

int QEI_updateRPM2(void){
    int currentPosition = QEI_getAbsolteAngleDegrees2();
    long currentTime = timers_getTimeInMicroseconds();

    int deltaPosition = currentPosition - lastMeasuredPosition2;
    long deltaTime = currentTime - lastMeasuredTime2;

    lastMeasuredPosition2 = currentPosition;
    lastMeasuredTime2 = currentTime;

    lastMeasuredRPM2 = (float)positionChange / timeChange * 1000000 * 60 / 360;

    return 0;
}

float QEI_getRPMMotor1(void)
{
    return lastMeasuredRPM1;
}

float QEI_getRPMMotor2(void)
{
    return lastMeasuredRPM2;
}



