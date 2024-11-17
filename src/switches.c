/*
 * File:   switches.c
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:04 PM
 */

#include "switches.h"
#include "IO.h"
#include "config/config.h"

#include <stddef.h>
#include <xc.h>

SwitchCallback SW1Callback = NULL;

void switches_setup(void)
{
    CNPU2bits.CN26PUE = 1;           // Enable internal pull-up resistor for RC5 (Look up the CNx name in datasheet for the pin)
    CNEN2bits.CN26IE = 0;            // Disable change notification on pin 20 (RA1)
    IFS1bits.CNIF = 0;               // Clear the change notification interrupt flag
    IEC1bits.CNIE = 1;               // Enable change notification interrupts
    IPC4bits.CNIP = SWITCH_PRIORITY; // Set change notification interrupt priority to 7
}

void switches_registerSW1Callback(SwitchCallback callback)
{
    CNEN2bits.CN26IE = 1; // Enable change notification on pin 20 (RA1)
    SW1Callback = callback;
}

void switches_removeSW1Callback(SwitchCallback callback)
{
    CNEN2bits.CN26IE = 0; // Disable change notification on pin 20 (RA1)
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