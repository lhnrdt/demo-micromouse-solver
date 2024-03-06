#include "IO.h"
#include "PLL.h"
#include "config.h"
#include "xc.h"
#include <libpic30.h>

void IO_setup()
{

    AD1PCFGL = 0b111111111111111; // set pin configuration, by default they are analogue

    // Configure analogue input pins (datasheet 11.3) for ADC1
    TRISBbits.TRISB2 = 1;
    AD1PCFGLbits.PCFG4 = 0; 
   
    TRISBbits.TRISB3 = 1;
    AD1PCFGLbits.PCFG5 = 0; 

    TRISCbits.TRISC0 = 1;
    AD1PCFGLbits.PCFG6 = 0;

    TRISCbits.TRISC1 = 1;
    AD1PCFGLbits.PCFG7 = 0;

    TRISCbits.TRISC2 = 1;
    AD1PCFGLbits.PCFG8 = 0;


    // set LEDs as output
    TRISAbits.TRISA9 = 0; // LED1
    TRISCbits.TRISC3 = 0; // LED2
    TRISCbits.TRISC4 = 0; // LED3
    TRISCbits.TRISC5 = 0; // LED4
    TRISAbits.TRISA4 = 0; // Front LED
    TRISBbits.TRISB9 = 0; // Back LED

    TRISAbits.TRISA8 = 0; // Orthogonal sensor activation pin
    TRISBbits.TRISB4 = 0; // Diagonal sensor activation pin

    TRISAbits.TRISA10 = 0; // H-Bridge output pin1 Channel A
    TRISAbits.TRISA7 = 0; // H-Bridge output pin2 Channel A
    TRISBbits.TRISB12 = 0; // H-Bridge output pin1 Channel B
    TRISBbits.TRISB11 = 0; // H-Bridge output pin2 Channel B
    TRISBbits.TRISB13 = 0; // H-Bridge Standby pin

    TRISBbits.TRISB7 = 0; // UART1 TX

    // PIN MAPPING

    // before we map, we need to unlock
    __builtin_write_OSCCONL(OSCCON & 0xbf); // clear bit 6 (unlock, they are usually write protected)

    // PERIPHERAL receives data from which INPUT
    RPINR18bits.U1RXR = RP_U1_RX; // mapped to RP9 is U1 RX, CHANGE THIS
    
    RPINR14bits.QEA1R = RP_QEI1_A; // mapped to RP3 is QEI Channel A
    RPINR14bits.QEB1R = RP_QEI1_B; // mapped to RP2 is QEI Channel B
    RPINR16bits.QEA2R = RP_QEI2_A; // mapped to RP7 is QEI Channel A
    RPINR16bits.QEB2R = RP_QEI2_B; // mapped to RP6 is QEI Channel B
    
    RPOR3bits.RP7R = 0b00011; // output bin RP8 gets data from peripheral U1 TX

    // OUTPUT PIN receives data from which PERIPHERAL,
    // see table 11-2 in datasheet to check peripheral codes

    // after mapping we lock again
    __builtin_write_OSCCONL(OSCCON | 0x40); // Lock PPS registers (lock again!)
    __delay_us(350);                        // short delay for changes to take effect,
}
