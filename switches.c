/*
 * File:   switches.c
 * Author: Johannes
 *
 * Created on November 23, 2023, 6:04 PM
 */

#include "switches.h"
#include "IOconfig.h"
#include <xc.h>

/**
 * Debounces the SW1 switch and calls the callback function when the switch is
 * pressed.
 */
void debounceSW1(void (*callback)(void))
{
    static unsigned int bounceStableCount = 0;
    if (SW1 && ++bounceStableCount == 10)
    {
        callback();
        bounceStableCount = 0;
    }
    else if (!SW1)
    {
        bounceStableCount = 0;
    }
}