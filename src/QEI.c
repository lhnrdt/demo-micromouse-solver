#include "QEI.h"
#include "IO.h"
#include "motors.h"
#include "sensors.h"
#include <stddef.h>
#include <xc.h>

QEICallback QEI1Callback = NULL;
QEICallback QEI2Callback = NULL;


int fullRotations1 = 0;         // Full rotations of motor 1
int fullRotations2 = 0;         // Full rotations of motor 2

int lastMeasuredPosition1 = 0;  // Last measured position of motor 1 - used to calculate RPM
unsigned long lastMeasuredTime1 = 0;     // Last measured time of motor 1 - used to calculate RPM
float lastMeasuredRPM1 = 0;     // Last calculated RPM of motor 1

int lastMeasuredPosition2 = 0;  // Last measured position of motor 2 - used to calculate RPM
unsigned long lastMeasuredTime2 = 0;     // Last measured time of motor 2 - used to calculate RPM
float lastMeasuredRPM2 = 0;     // Last calculated RPM of motor 2


/**
 * @brief Sets up the Quadrature Encoder Interface (QEI).
 * 
 * This function initializes the QEI module and configures its settings.
 * It should be called before using any QEI-related functionality.
 */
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


/**
 * Registers a callback function for QEI1.
 *
 * @param callback The callback function to be registered.
 */
void QEI_registerQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 1; // Enable QEI1 interrupt
    QEI1Callback = callback;
}


/**
 * Registers a callback function for QEI2.
 *
 * @param callback The callback function to be registered.
 */
void QEI_registerQEI2Callback(QEICallback callback)
{
    IEC3bits.QEI2IE = 1; // Enable QEI2 interrupt
    QEI2Callback = callback;
}


/**
 * @brief Removes the specified callback function from the QEI1 module.
 *
 * This function removes the specified callback function from the QEI1 module.
 *
 * @param callback The callback function to be removed.
 */
void QEI_removeQEI1Callback(QEICallback callback)
{
    IEC3bits.QEI1IE = 0; // Disable QEI1 interrupt
    QEI1Callback = NULL;
}


/**
 * @brief Removes the specified callback function from the QEI2 module.
 *
 * This function removes the specified callback function from the QEI2 module.
 *
 * @param callback The callback function to be removed.
 */
void QEI_removeQEI2Callback(QEICallback callback)
{
    IEC3bits.QEI2IE = 0; // Disable QEI2 interrupt
    QEI2Callback = NULL;
}


/**
 * @brief Get the absolute angle in degrees for QEI1.
 * 
 * @return The absolute angle in degrees.
 */
long QEI_getAbsolteAngleDegrees1(void)
{
    float fracRotation = (float)POS1CNT / MAX1CNT;
    return fullRotations1 * 360 + fracRotation * 360;
}


/**
 * @brief Get the absolute angle in degrees.
 *
 * This function returns the absolute angle in degrees.
 *
 * @return The absolute angle in degrees.
 */
long QEI_getAbsolteAngleDegrees2(void)
{
    float fracRotation = (float)POS2CNT / MAX2CNT;
    return fullRotations2 * 360 + fracRotation * 360;
}


/**
 * @brief Interrupt service routine for QEI1 interrupt.
 * 
 * This function is called when the QEI1 interrupt occurs. It is an interrupt service routine (ISR)
 * that handles the interrupt and performs the necessary actions.
 */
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


/**
 * @brief Interrupt service routine for QEI2 interrupt.
 * 
 * This function is called when the QEI2 interrupt occurs. It is an interrupt service routine (ISR)
 * that handles the interrupt and performs the necessary actions.
 */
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


/**
 * @brief Updates the RPM (Rotations Per Minute) for QEI1. This function should be called periodically to update the RPM value.
 * 
 * @return 0 for timer repeat
 */
int QEI_updateRPM1(void){
    long currentPosition = QEI_getAbsolteAngleDegrees1();
    long currentTime = timers_getTimeInMicroseconds();

    int deltaPosition = currentPosition - lastMeasuredPosition1;
    int deltaTime = currentTime - lastMeasuredTime1;

    lastMeasuredPosition1 = currentPosition;
    lastMeasuredTime1 = currentTime;

    lastMeasuredRPM1 = (float)positionChange / timeChange * 1000000 * 60 / 360;

    return 0;
}

/**
 * @brief Updates the RPM (Rotations Per Minute) for QEI2. This function should be called periodically to update the RPM value.
 * 
 * @return 0 for timer repeat
**/
int QEI_updateRPM2(void){
    long currentPosition = QEI_getAbsolteAngleDegrees2();
    long currentTime = timers_getTimeInMicroseconds();

    int deltaPosition = currentPosition - lastMeasuredPosition2;
    int deltaTime = currentTime - lastMeasuredTime2;

    lastMeasuredPosition2 = currentPosition;
    lastMeasuredTime2 = currentTime;

    lastMeasuredRPM2 = (float)positionChange / timeChange * 1000000 * 60 / 360;

    return 0;
}

/**
 * @brief Get the RPM (Rotations Per Minute) for QEI1.
 * 
 * @return The RPM value.
 */
float QEI_getRPMMotor1(void)
{
    return lastMeasuredRPM1;
}

/**
 * @brief Get the RPM (Rotations Per Minute) for QEI2.
 * 
 * @return The RPM value.
 */
float QEI_getRPMMotor2(void)
{
    return lastMeasuredRPM2;
}



