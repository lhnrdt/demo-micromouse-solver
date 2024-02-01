#include "xc.h"
#include "IOconfig.h"



/**
 * Configures the inputs and outputs of the system.
*/
void setupIO()
{

    int i;
    AD1PCFGL=0b1111111111011110; //set pin configuration, by default they are analogue
    
    // Configure analogue input pins (datasheet 11.3) for ADC1
    // TRISAbits.TRISA0 = 1;   // for ADC to sample voltage from AN0, set it to input 
    //AD1PCFGLbits.PCFG0 = 0; // Then set it to analogue mode
    
    // set LEDs as output
    TRISBbits.TRISB15 = 0;
    TRISBbits.TRISB14 = 0;
    TRISBbits.TRISB13 = 0;
    TRISBbits.TRISB12 = 0;
    
    TRISBbits.TRISB8=0;// UART1 TX

    //PIN MAPPING
    
    //before we map, we need to unlock
    __builtin_write_OSCCONL(OSCCON & 0xbf); // clear bit 6 (unlock, they are usually write protected)
    
    // PERIPHERAL receives data from which INPUT  
    RPINR18bits.U1RXR = 9; //mapped to RP9 is U1 RX, CHANGE THIS

    
    //PERIPHERAL QEA Encoder 1, receives data from RP10
   // RPINR14bits.QEA1R = 10; 
    //PERIPHERAL QEB Encoder 1, receives data from RP11
   // RPINR14bits.QEB1R = 11;
    
    
    //OUTPUT PIN receives data from which PERIPHERAL, 
    //see table 11-2 in datasheet to check peripheral codes 
    RPOR4bits.RP8R = 0b00011; //output bin RP2 gets data from peripheral U1 TX 

   
    //after mapping we lock again
     __builtin_write_OSCCONL(OSCCON | 0x40); // Lock PPS registers (lock again!)
     
    for (i = 0; i < 30000; i++); // short dirty delay for changes to take effect,

    LED4=LEDOFF;
    LED5=LEDOFF;
    LED6=LEDOFF;
    LED7=LEDOFF;
}
