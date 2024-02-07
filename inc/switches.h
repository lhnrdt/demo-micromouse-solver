/*
 * File:   switches.h
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:05 PM
 */

#ifndef SWITCHES_H
#define SWITCHES_H

#include <xc.h>
#include <stddef.h>

typedef void (*SwitchCallback)(void);

void setupSwitches(void);
void registerSW1Callback(SwitchCallback callback);
void removeSW1Callback(SwitchCallback callback);

#endif /* SWITCHES_H */
