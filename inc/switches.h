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

void switches_setup(void);
void switches_registerSW1Callback(SwitchCallback callback);
void switches_removeSW1Callback(SwitchCallback callback);

#endif /* SWITCHES_H */
