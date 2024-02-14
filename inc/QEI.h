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
void QEI_setup1(void);
void QEI_registerQEI1Callback(QEICallback callback);
void QEI_removeQEI1Callback(QEICallback callback);
int QEI_getAbsolteAngleDegrees1(void);
#endif /* QEI_H */
