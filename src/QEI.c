#include "QEI.h"
#include "IO.h"
#include "config.h"
#include "motors.h"
#include "sensors.h"
#include "timers.h"
#include <stddef.h>
#include <xc.h>

QEICallback QEI1Callback = NULL;
QEICallback QEI2Callback = NULL;

static long fullRotationsLeft = 0;  // Full rotations of motor 1
static long fullRotationsRight = 0; // Full rotations of motor 2

static float lastMeasuredRPMLeft = 0;          // Last calculated RPM of motor 2
static float lastMeasuredRPMRight = 0;          // Last calculated RPM of motor 2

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

    DFLT1CONbits.QECK = 0b000; // 1:1 clock divide
    DFLT1CONbits.QEOUT = 0;    // Digital filter output is disabled

    IEC3bits.QEI1IE = 1; // Enable QEI1 interrupt
    IFS3bits.QEI1IF = 0; // Clear QEI1 interrupt flag

    // interrupt priority
    IPC14bits.QEI1IP = 7; // set the QEI1 interrupt priority

    MAX1CNT = SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE; // set overflow value to one rotation (16ppr * 33:1 * 4xMode)

    // QEI2Control bits
    QEI2CONbits.CNTERR = 0;                            // reset counter error bit
    QEI2CONbits.QEISIDL = 0;                           // Continue in idle mode
    QEI2CONbits.UPDN = 1;                              // Position counter direction 1 = positive; 0 = negative
    QEI2CONbits.QEIM = QEI_XMODE == 4 ? 0b111 : 0b101; // Quadrature Encoder Interface enabled (x4 mode) with position counter reset by match
    QEI2CONbits.SWPAB = 1;                             // Channel A/B not swapped
    QEI2CONbits.PCDOUT = 0;                            // Position counter direction status output is disabled (normal I/O pin operation
    QEI2CONbits.POSRES = 0;                            // Position Counter Reset Enable bit

    DFLT2CONbits.QECK = 0b000; // 1:1 clock divide
    DFLT2CONbits.QEOUT = 0;    // Digital filter output is disabled

    IEC4bits.QEI2IE = 1; // Enable QEI2 interrupt
    IFS4bits.QEI2IF = 6; // Clear QEI2 interrupt flag
    // interrupt priority
    IPC18bits.QEI2IP = 7; // set the QEI2 interrupt priority

    MAX2CNT = SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE; // set overflow value to one rotation (16ppr * 33:1 * 4xMode)
}

void QEI_registerQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 1; // Enable QEI1 interrupt
    QEI1Callback = callback;
}

void QEI_registerQEI2Callback(QEICallback callback)
{
    IEC4bits.QEI2IE = 1; // Enable QEI2 interrupt
    QEI2Callback = callback;
}

void QEI_removeQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 0; // Disable QEI1 interrupt
    QEI1Callback = NULL;
}

void QEI_removeQEI2Callback(QEICallback callback)
{
    IEC4bits.QEI2IE = 0; // Disable QEI2 interrupt
    QEI2Callback = NULL;
}

long QEI_getAbsolteAngleDegreesLeft(void)
{
    unsigned int posCount = POS1CNT;
    float fracRotation = (float)posCount / MAX1CNT;
    return fullRotationsLeft * 360 + fracRotation * 360;
}

long QEI_getAbsolteAngleDegreesRight(void)
{
    unsigned int posCount = POS2CNT;
    float fracRotation = (float)posCount / MAX2CNT;
    return fullRotationsRight * 360 + fracRotation * 360;
}

void __attribute__((interrupt, no_auto_psv)) _QEI1Interrupt(void)
{
    IFS3bits.QEI1IF = 0; // Clear QEI1 interrupt flag

    IO_LED1 = !IO_LED1;
    unsigned int posCount = POS1CNT;
    if (posCount < MAX1CNT / 2)
        fullRotationsLeft++;
    else
        fullRotationsLeft--;


    if (QEI1Callback != NULL)
    {
        QEI1Callback();
    }
}

void __attribute__((interrupt, no_auto_psv)) _QEI2Interrupt(void)
{
    IO_LED2 = !IO_LED2;
    IFS4bits.QEI2IF = 0; // Clear QEI2 interrupt flag
    unsigned int posCount = POS2CNT;
    if (posCount < MAX2CNT / 2)
        fullRotationsRight++;
    else
        fullRotationsRight--;


    if (QEI2Callback != NULL)
    {
        QEI2Callback();
    }
}

int QEI_updateRPMLeft(void)
{

    static long lastMeasuredPositionLeft = 0;      // Last measured position of motor 2 - used to calculate RPM
    static unsigned long lastMeasuredTimeLeft = 0; // Last measured time of motor 2 - used to calculate RPM

    long currentPosition = ENCODER_LEFT;
    unsigned long currentTime = timers_getTimeInUS();

    long deltaPosition = currentPosition - lastMeasuredPositionLeft;
    unsigned long deltaTime = currentTime - lastMeasuredTimeLeft;

    lastMeasuredPositionLeft = currentPosition;
    lastMeasuredTimeLeft = currentTime;

    float newMeasurement = (float)deltaPosition / deltaTime * 1000000 * 60 / 360;

    if (fabs(newMeasurement) < MOTORS_MAX_RPM)
    {
        lastMeasuredRPMLeft = (1-QEI_RPM_SMOOTHING_FACTOR) * newMeasurement + QEI_RPM_SMOOTHING_FACTOR * lastMeasuredRPMLeft;
    }
    return 0;
}

int QEI_updateRPMRight(void)
{

    static long lastMeasuredPositionRight = 0;      // Last measured position of motor 2 - used to calculate RPM
    static unsigned long lastMeasuredTimeRight = 0; // Last measured time of motor 2 - used to calculate RPM

    long currentPosition = ENCODER_RIGHT;
    unsigned long currentTime = timers_getTimeInUS();

    long deltaPosition = currentPosition - lastMeasuredPositionRight;
    unsigned long deltaTime = currentTime - lastMeasuredTimeRight;

    lastMeasuredPositionRight = currentPosition;
    lastMeasuredTimeRight = currentTime;

    float newMeasurement = (float)deltaPosition / deltaTime * 1000000 * 60 / 360;

    if (fabs(newMeasurement) < MOTORS_MAX_RPM)
    {
        lastMeasuredRPMRight = (1-QEI_RPM_SMOOTHING_FACTOR) * newMeasurement + QEI_RPM_SMOOTHING_FACTOR * lastMeasuredRPMRight;
    }

    return 0;
}

float QEI_getRPMLeft(void)
{
    return lastMeasuredRPMLeft;
}

float QEI_getRPMRight(void)
{
    return lastMeasuredRPMRight;
}
