/*
 * File:   ADC.h
 * Author: proto
 *
 * Created on December 6, 2023, 2:02 PM
 */

#ifndef BATTERY_H
#define BATTERY_H

/**
 * Returns the charching status of the battery in %
 * TODO: Implement the function
 */
void battery_getStatus();

/**
 * Retruns an alert when the charching status gets below 15%
 * TODO: Implement the function
 */
void battery_loadingAlert();

#endif /* BATTERY_H */