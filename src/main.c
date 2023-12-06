/*
 * File:   main.c
 * Author: Alexander Lenz
 *
 * Created on 27 Nov 2020, 09:36
 */

/// Include headers-------------------------------
#include "configBits.h"
#include "boot.h"
#include <stdio.h>
#include "xc.h"

#include "myTimers.h"
#include "LEDcontrol.h"
#include "serialComms.h"

/**
 * 
*/
int main()
{
    setup();

    while (1)
    {
    }

    return 0;
}
