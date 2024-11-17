#include "PLL.h"
#include "config/config.h"
#include <xc.h>

/**
 * Sets up the PLL
 */
void PLL_setup()
{

#if (CRYSTAL_FREQUENCY_HZ == 16000000UL) // 16 MHz

    /*** PLL setup --------------------------------------------------
     * The external PLL runs at 16MHz
     * PLL is used to generate 80.0 MHz clock (FOSC)
     * The relationship between PLL and cycle frequency: FCY = FOSC/2
     * Have a look at "PLL Configuration" paragraph in the mcu manual

     * Result: FCY = 0.5 * (16MHz*20/(2*2)) = 40.0 MIPS, Tcycle=25nsec
---------------------------------------------------------------------***/
    PLLFBDbits.PLLDIV = 18;    // set PPL to M=20 (18+2)
    CLKDIVbits.PLLPRE = 0;     // N1 = input/2
    CLKDIVbits.PLLPOST = 0b00; // N2 = output/2

#elif (CRYSTAL_FREQUENCY_HZ == 7372800UL) // 7.3728 MHz

    /*** PLL setup --------------------------------------------------
     * The external PLL runs at 7.3728 MHz
     * PLL is used to generate 79.88 MHz clock (FOSC)
     * The relationship between PLL and cycle frequency: FCY = FOSC/2
     * Have a look at "PLL Configuration" paragraph in the mcu manual
     * Result: FCY = 0.5 * (7.3728 MHz*65/(3*2)) = 39.94 MIPS, which is
     * not exactly Tcycle=25nsec, but close enough for our purposes
     *
     * Note: PLL_FREQENCY / N1 needs to be within 0.8 MHz to 8 MHz
     *      (PLL_FREQENCY / N1) * M needs to be within 100 MHz to 200 MHz
    ---------------------------------------------------------------------***/
    CLKDIVbits.PLLPRE = 1;     // N1 = input/3
    PLLFBDbits.PLLDIV = 63;    // set PPL to M=65 (43+2)
    CLKDIVbits.PLLPOST = 0b00; // N2 = output/2

#elif (CRYSTAL_FREQUENCY_HZ == 20000000UL)

    /*** PLL setup --------------------------------------------------
    * The external PLL runs at 20 MHz
    * PLL is used to generate 80.0 MHz clock (FOSC)
    * The relationship between PLL and cycle frequency: FCY = FOSC/2
    * Have a look at "PLL Configuration" paragraph in the mcu manual

    * Result: FCY = 0.5 * (20MHz*24/(3*2)) = 40.0 MIPS, Tcycle=25nsec
    ---------------------------------------------------------------------***/
    PLLFBDbits.PLLDIV = 22;    // set PPL to M=24 (22+2)
    CLKDIVbits.PLLPRE = 1;     // N1 = input/3
    CLKDIVbits.PLLPOST = 0b00; // N2 = output/2#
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