#include "QEI.h"
#include "IO.h"
#include "config.h"
#include "globalTimer.h"
#include "math.h"
#include "motors.h"
#include "sensors.h"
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

long QEI_getEncoderTicksLeft(void)
{
    unsigned int posCount = POS1CNT;
    long totalTicks = qeiStateLeft.fullRotations * MAX1CNT + posCount;
    return totalTicks;
}

long QEI_getEncoderTicksRight(void)
{
    unsigned int posCount = POS2CNT;
    long totalTicks = qeiStateRight.fullRotations * MAX2CNT + posCount;
    return totalTicks;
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
    // Update Function Header

    static long lastPositionLeft = 0;                    // Static variables to keep track of the last position of the left motor (in Degrees)
    static long lastPositionRight = 0;                   // Static variables to keep track of the last position of the right motor (in Degrees)
    static unsigned long lastTimeStamp = 0;              // Static variable to keep track of the last time the function was called
    unsigned long timeStamp = globalTimer_getTimeInUS(); // Get the current time in microseconds

    // Update Function Body

    long deltaTimeUS = timeStamp - lastTimeStamp;          // Calculate the time difference in microseconds
    lastTimeStamp = timeStamp;                             // Update the last time stamp
    if (deltaTimeUS <= 0 || deltaTimeUS > QEI_MAX_DELTA_T) // Avoid division by zero and limit the maximum time difference
    {
        return 0;
    }

    long currentPosLeft = QEI_getEncoderTicksLeft();   // Get the current position of the left motor
    long currentPosRight = QEI_getEncoderTicksRight(); // Get the current position of the right motor

    long deltaPositionLeft = currentPosLeft - lastPositionLeft;    // Calculate the change in position of the left motor
    long deltaPositionRight = currentPosRight - lastPositionRight; // Calculate the change in position of the right motor

    lastPositionLeft = currentPosLeft;   // Update the last position of the left motor
    lastPositionRight = currentPosRight; // Update the last position of the right motor

    float RPMLeft = (float)deltaPositionLeft / deltaTimeUS * TICKS_PER_US_TO_RPM_FACTOR;   // Calculate the RPM of the left motor
    float RPMRight = (float)deltaPositionRight / deltaTimeUS * TICKS_PER_US_TO_RPM_FACTOR; // Calculate the RPM of the right motor

    if (fabs(RPMLeft) < MOTORS_MAX_RPM * 1.5) // Limit the maximum RPM
    {
        qeiStateLeft.RPM *= QEI_RPM_SMOOTHING_FACTOR;                 // Smooth the RPM
        qeiStateLeft.RPM += RPMLeft * (1 - QEI_RPM_SMOOTHING_FACTOR); // Smooth the RPM
    }
    if (fabs(RPMRight) < MOTORS_MAX_RPM * 1.5) // Limit the maximum RPM
    {
        qeiStateRight.RPM *= QEI_RPM_SMOOTHING_FACTOR;                  // Smooth the RPM
        qeiStateRight.RPM += RPMRight * (1 - QEI_RPM_SMOOTHING_FACTOR); // Smooth the RPM
    }

    return 0; // Return 0 to indicate that the function was executed successfully
}

float QEI_getRPMLeft(void)
{
    return qeiStateLeft.RPM;
}

float QEI_getRPMRight(void)
{
    return qeiStateRight.RPM;
}
