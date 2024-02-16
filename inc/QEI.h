/*
 * File:   QEI.h
 * Author: proto
 *
 * Created on February 13, 2024, 3:55 PM
 */

#ifndef QEI_H
#define QEI_H

#define QEI_XMODE 4

typedef void (*QEICallback)(void);
void QEI_setup(void);

void QEI_registerQEI1Callback(QEICallback callback);
void QEI_registerQEI2Callback(QEICallback callback);

void QEI_removeQEI1Callback(QEICallback callback);
void QEI_removeQEI2Callback(QEICallback callback);

int QEI_getAbsolteAngleDegrees1(void);
int QEI_getAbsolteAngleDegrees2(void);

int QEI_updateRPM1(void);
int QEI_updateRPM2(void);

float QEI_getRPMMotor1(void);
float QEI_getRPMMotor2(void);

#endif /* QEI_H */
