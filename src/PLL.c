#include "PLL.h"
#include <xc.h>

/**
 * Sets up the PLL
 */
void PLL_setup()
{

#if (PLL_FREQUENCY == 16000000UL) // 16 MHz

    /*** PLL setup --------------------------------------------------
     * The external PLL runs at 16MHz
     * PLL is used to generate 80.0 MHz clock (FOSC)
     * The relationship between PLL and cycle frequency: FCY = FOSC/2
     * Have a look at "PLL Configuration" paragraph in the mcu manual

     * Result: FCY = 0.5 * (16MHz*20/(2*2)) = 40.0 MIPS, Tcycle=25nsec
---------------------------------------------------------------------***/
    PLLFBDbits.PLLDIV = 18;    // set PPL to M=20 (18+2)
    CLKDIVbits.PLLPRE = 0;     // N1 = input/2
    CLKDIVbits.PLLPOST = 0x00; // N2 = output/2

#elif (PLL_FREQUENCY == 7372800UL) // 7.3728 MHz

    /*** PLL setup --------------------------------------------------
     * The external PLL runs at 7.3728 MHz
     * PLL is used to generate 80.0 MHz clock (FOSC)
     * The relationship between PLL and cycle frequency: FCY = FOSC/2
     * Have a look at "PLL Configuration" paragraph in the mcu manual

     * Result: FCY = 0.5 * (7.3728 MHz*217/(5*4)) = 39.99744 MIPS, which is
     * not exactly Tcycle=25nsec, but close enough for our purposes
    ---------------------------------------------------------------------***/
    PLLFBDbits.PLLDIV = 215;   // set PPL to M=217 (215+2)
    CLKDIVbits.PLLPRE = 3;     // N1 = input/5
    CLKDIVbits.PLLPOST = 0x01; // N2 = output/4

#elif (PLL_FREQUENCY == 20000000UL)

    /*** PLL setup --------------------------------------------------
    * The external PLL runs at 20 MHz
    * PLL is used to generate 80.0 MHz clock (FOSC)
    * The relationship between PLL and cycle frequency: FCY = FOSC/2
    * Have a look at "PLL Configuration" paragraph in the mcu manual

    * Result: FCY = 0.5 * (20MHz*20/(2*2)) = 40.0 MIPS, Tcycle=25nsec
    ---------------------------------------------------------------------***/
    PLLFBDbits.PLLDIV = 14;    // set PPL to M=16 (14+2)
    CLKDIVbits.PLLPRE = 0;     // N1 = input/2
    CLKDIVbits.PLLPOST = 0x00; // N2 = output/2
#endif
    // SEVEN_MEG_OSC == 0

    /* Clock switch to incorporate PLL*/
    __builtin_write_OSCCONH(0x03); // Initiate Clock Switch to Primary

    // PLL with PLL (NOSC=0b011)
    __builtin_write_OSCCONL(OSCCON || 0x01); // Start clock switching

    while (OSCCONbits.COSC != 0b011) {}
    // In reality, give some time to the PLL to lock
    while (OSCCONbits.LOCK != 1) {} // Wait for PPL to lock
}