/*
 * File:   QEI.h
 * Author: proto
 *
 * Created on February 13, 2024, 3:55 PM
 */

#ifndef QEI_H
#define QEI_H

#include "config.h"

#if SIM_SIMULATION_MODE == 1
#define ENCODER_LEFT simulation_getSensorReading(5)      // left encoder reading
#define ENCODER_RIGHT simulation_getSensorReading(6)     // right encoder readingxs
#else
#define ENCODER_LEFT QEI_getAbsolteAngleDegreesLeft()
#define ENCODER_RIGHT QEI_getAbsolteAngleDegreesRight()
#endif

#define RPM_LEFT QEI_getRPMLeft()
#define RPM_RIGHT QEI_getRPMRight()



typedef void (*QEICallback)(void); // Typedef for a callback function used in Quadrature Encoder Interface (QEI) module.

/**
 * @brief Sets up the Quadrature Encoder Interface (QEI).
 *
 * This function initializes the QEI module and configures its settings.
 * It should be called before using any QEI-related functionality.
 */
void QEI_setup(void);

/**
 * Registers a callback function for QEI1.
 *
 * @param callback The callback function to be registered.
 */
void QEI_registerQEI1Callback(QEICallback callback);

/**
 * Registers a callback function for QEI2.
 *
 * @param callback The callback function to be registered.
 */
void QEI_registerQEI2Callback(QEICallback callback);

/**
 * @brief Removes the specified callback function from the QEI1 module.
 *
 * This function removes the specified callback function from the QEI1 module.
 *
 * @param callback The callback function to be removed.
 */
void QEI_removeQEI1Callback(QEICallback callback);

/**
 * @brief Removes the specified callback function from the QEI2 module.
 *
 * This function removes the specified callback function from the QEI2 module.
 *
 * @param callback The callback function to be removed.
 */
void QEI_removeQEI2Callback(QEICallback callback);

/**
 * @brief Get the absolute angle in degrees for QEI1.
 *
 * @return The absolute angle in degrees.
 */
long QEI_getAbsolteAngleDegreesLeft(void);

/**
 * @brief Get the absolute angle in degrees.
 *
 * This function returns the absolute angle in degrees.
 *
 * @return The absolute angle in degrees.
 */
long QEI_getAbsolteAngleDegreesRight(void);

/**
 * @brief Interrupt service routine for QEI1 interrupt.
 *
 * This function is called when the QEI1 interrupt occurs. It is an interrupt service routine (ISR)
 * that handles the interrupt and performs the necessary actions.
 */
void __attribute__((interrupt, no_auto_psv)) _QEI1Interrupt(void);

/**
 * @brief Interrupt service routine for QEI2 interrupt.
 *
 * This function is called when the QEI2 interrupt occurs. It is an interrupt service routine (ISR)
 * that handles the interrupt and performs the necessary actions.
 */
void __attribute__((interrupt, no_auto_psv)) _QEI2Interrupt(void);

/**
 * @brief Updates the RPM (Rotations Per Minute) for QEI1. This function should be called periodically to update the RPM value.
 *
 * @return 0 for timer repeat
 */
int QEI_updateRPMLeft(void);

/**
 * @brief Updates the RPM (Rotations Per Minute) for QEI2. This function should be called periodically to update the RPM value.
 *
 * @return 0 for timer repeat
 **/
int QEI_updateRPMRight(void);

/**
 * @brief Get the RPM (Rotations Per Minute) for QEI1.
 *
 * @return The RPM value.
 */
float QEI_getRPMLeft(void);

/**
 * @brief Get the RPM (Rotations Per Minute) for QEI2.
 *
 * @return The RPM value.
 */
float QEI_getRPMRight(void);

#endif /* QEI_H */
