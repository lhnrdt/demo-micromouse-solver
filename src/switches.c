/*
 * File:   switches.c
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:04 PM
 */

#include "switches.h"
#include "IO.h"
#include "config.h"

#include <stddef.h>
#include <xc.h>

SwitchCallback SW1Callback = NULL;

void switches_setup(void)
{
    CNPU2bits.CN27PUE = 1; // Disable pull-up resistor on pin 27 (RB5)
    CNEN2bits.CN27IE = 0;  // Disable change notification on pin 27 (RB5)
    IFS1bits.CNIF = 0;     // Clear the change notification interrupt flag
    IEC1bits.CNIE = 1;     // Enable change notification interrupts
    IPC4bits.CNIP = 7;     // Set change notification interrupt priority to 7
}

void switches_registerSW1Callback(SwitchCallback callback)
{
    CNEN2bits.CN27IE = 1; // Enable change notification on pin 27 (RB5)
    SW1Callback = callback;
}

void switches_removeSW1Callback(SwitchCallback callback)
{
    CNEN2bits.CN27IE = 0; // Disable change notification on pin 27 (RB5)
    SW1Callback = NULL;
}

// change notification interrupt service routine (triggered if SW1 changes)
void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void)
{
    IFS1bits.CNIF = 0; // Clear the change notification interrupt flag

    if (IO_SW1 && SW1Callback != NULL)
    {
        SW1Callback();
    }
}