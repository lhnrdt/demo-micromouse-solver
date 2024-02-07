/*
 * File:   switches.c
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:04 PM
 */

#include "switches.h"
#include "IOconfig.h"
#include <xc.h>
#include <stddef.h>

SwitchCallback SW1Callback = NULL;

void setupSwitches(void)
{
    CNPU2bits.CN27PUE = 1; // Disable pull-up resistor on pin 27 (RB5)
    CNEN2bits.CN27IE = 0;  // Disable change notification on pin 27 (RB5)
    IFS1bits.CNIF = 0;     // Clear the change notification interrupt flag
    IEC1bits.CNIE = 1;     // Enable change notification interrupts
    IPC4bits.CNIP = 7;     // Set change notification interrupt priority to 7
}

void registerSW1Callback(SwitchCallback callback)
{
    CNEN2bits.CN27IE = 1; // Enable change notification on pin 27 (RB5)
    SW1Callback = callback;
}

void removeSW1Callback(SwitchCallback callback)
{
    CNEN2bits.CN27IE = 0; // Disable change notification on pin 27 (RB5)
    SW1Callback = NULL;
}

/**
 * TODO: add a debounce function to the switch
*/
void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void)
{
    static unsigned long lastInterruptTime = 0;
    IFS1bits.CNIF = 0; // Clear the change notification interrupt flag
    if (SW1)
    {
        if (SW1Callback != NULL)
        {
            SW1Callback();
        }
    }
}