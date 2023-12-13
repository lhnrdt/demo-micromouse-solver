/* 
 * File:   motorControls.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORCONTROLS_H
#define	MOTORCONTROLS_H
#include <xc.h>

/**
 * Initializes Motors
 */
void initMotors(void);

/**
 * Sets speed for left motor
 * @param speed in m/s
 */
void setMotorLeft(float speed);

/**
 * Sets speed for right motor
 * @param speed in m/s
 */
void setMotorRight(float speed);


#endif	/* MOTORCONTROLS_H */

