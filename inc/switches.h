/*
 * File:   switches.h
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:05 PM
 */

#ifndef SWITCHES_H
#define SWITCHES_H

#include <stddef.h>
#include <xc.h>

typedef void (*SwitchCallback)(void);

/**
 * @brief Initializes the switches
 */
void switches_setup(void);

/**
 * @brief Registers a callback function for the SW1 interrupt
 */
void switches_registerSW1Callback(SwitchCallback callback);

/**
 * @brief Removes a callback function for the SW1 interrupt
 */
void switches_removeSW1Callback(SwitchCallback callback);

#endif /* SWITCHES_H */
