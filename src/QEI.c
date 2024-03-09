#include "QEI.h"
#include "IO.h"
#include "config.h"
#include "motors.h"
#include "sensors.h"
#include "timers.h"
#include <stddef.h>
#include <xc.h>

static QEIState qeiStateLeft;
static QEIState qeiStateRight;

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
    IPC14bits.QEI1IP = QEI_PRIORITY; // set the QEI1 interrupt priority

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
    IFS4bits.QEI2IF = 0; // Clear QEI2 interrupt flag

    // interrupt priority
    IPC18bits.QEI2IP = QEI_PRIORITY; // set the QEI2 interrupt priority

    MAX2CNT = SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE; // set overflow value to one rotation (16ppr * 33:1 * 4xMode)

    qeiStateLeft.fullRotations = 0;
    qeiStateLeft.RPM = 0.0;

    qeiStateRight.fullRotations = 0;
    qeiStateRight.RPM = 0.0;
}

long QEI_getAngleLeft(void)
{
    unsigned int posCount = POS1CNT;
    float fracRotation = (float)posCount / MAX1CNT;
    return qeiStateLeft.fullRotations * 360 + fracRotation * 360;
}

long QEI_getAngleRight(void)
{
    unsigned int posCount = POS2CNT;
    float fracRotation = (float)posCount / MAX2CNT;
    return qeiStateRight.fullRotations * 360 + fracRotation * 360;
}

void __attribute__((interrupt, no_auto_psv)) _QEI1Interrupt(void)
{
    IFS3bits.QEI1IF = 0; // Clear QEI1 interrupt flag

    unsigned int posCount = POS1CNT;
    if (posCount < MAX1CNT / 2)
        qeiStateLeft.fullRotations++;
    else
        qeiStateLeft.fullRotations--;
}

void __attribute__((interrupt, no_auto_psv)) _QEI2Interrupt(void)
{

    IFS4bits.QEI2IF = 0; // Clear QEI2 interrupt flag
    unsigned int posCount = POS2CNT;
    if (posCount < MAX2CNT / 2)
        qeiStateRight.fullRotations++;
    else
        qeiStateRight.fullRotations--;
}

int QEI_updateRPM(void)
{

    static unsigned long lastTime = 0; // Last measured time - used to calculate RPM

    static long lastPositionLeft = 0; // Last measured position of motor 1 - used to calculate RPM
    static long lastPositionRight = 0; // Last measured position of motor 2 - used to calculate RPM

    long currentPositionLeft = ENCODER_LEFT;
    long currentPositionRight = ENCODER_RIGHT;

    unsigned long currentTime = timers_getTimeInUS();

    long deltaPositionLeft = currentPositionLeft - lastPositionLeft;
    long deltaPositionRight = currentPositionRight - lastPositionRight;
    
    unsigned long deltaTime = currentTime - lastTime;


    float rpmLeft = ((float)deltaPositionLeft / deltaTime) * DEG_PER_US_TO_RPM_FACTOR;
    float rpmRight = ((float)deltaPositionRight / deltaTime) * DEG_PER_US_TO_RPM_FACTOR;

    if (fabs(rpmLeft) < MOTORS_MAX_RPM)
    {
        qeiStateLeft.RPM *= QEI_RPM_SMOOTHING_FACTOR;
        qeiStateLeft.RPM += rpmLeft * (1 - QEI_RPM_SMOOTHING_FACTOR);
    }
    if (fabs(rpmRight) < MOTORS_MAX_RPM)
    {
        qeiStateRight.RPM *= QEI_RPM_SMOOTHING_FACTOR;
        qeiStateRight.RPM += rpmRight * (1 - QEI_RPM_SMOOTHING_FACTOR);
    }
    return 0;
}

float QEI_getRPMLeft(void)
{
    return qeiStateLeft.RPM;
}

float QEI_getRPMRight(void)
{
    return qeiStateRight.RPM;
}
