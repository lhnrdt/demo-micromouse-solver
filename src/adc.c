
/*! \file   adc.c
 * Author: Alexander Lenz
 *
 * Created on 10 Oct 2018, 16:53
 */

#include "adc.h"
#include <xc.h>




void startADC1(void)
{
        AD1CON1bits.ADON=1; //set on-bit
        AD1CON1bits.ASAM=1;
}


/**
 * Configures AD1 to sample AN0, 12-bit precision, write unsigned integer into DMA
 * 
*/
void setupADC1()
{
    // see datasheet 22.2 or Alex's guide 8.2
    
    // begin CON1 config
    
    AD1CON1bits.ADON = 0;   // disable ADC1 module
    AD1CON1bits.ADSIDL=0;   //no sampling in idle mode
    AD1CON1bits.ADDMABM=1;  //DMA channels are written in order of conversion
    AD1CON1bits.AD12B=1;    // 12-bit operation
    AD1CON1bits.SIMSAM=1;   // simultaneous sampling in 10 bit mode unimplemented in 12bit mode
    AD1CON1bits.FORM=0b00;  //format is unsigned integer
    AD1CON1bits.SSRC=0b111; //see comment below for options
            
    //   SSRC (Sample Clock Source Select bits) options:
    //   111 = Internal counter ends sampling and starts conversion (auto-convert)
    //   110 = Reserved
    //   101 = Motor Control PWM2 interval ends sampling and starts conversion
    //   100 = GP timer (Timer5 for ADC1) compare ends sampling and starts conversion
    //   011 = Motor Control PWM1 interval ends sampling and starts conversion
    //   010 = GP timer (Timer3 for ADC1) compare ends sampling and starts conversion
    //   001 = Active transition on INT0 pin ends sampling and starts conversion
    //   000 = Clearing sample bit ends sampling and starts conversion

    AD1CON1bits.ASAM=0; // (disable autostart sampling) sampling starts not immediately after last conversion but when SAMP bit is set
    AD1CON1bits.SAMP=0; // (Sample Enable bit) bit is automatically set if ASAM=1 (auto-sampling)
    //AD1CON1bist.DONE=x; //bit set by hardware when conversion done (we dont need since we use DMA)


    // begin ADCON2 config

    AD1CON2bits.VCFG=0b000; //select Vref+ and Vref- as internal reference voltage: 000 is AVdd
    AD1CON2bits.CSCNA=1;    //enable analog input SCAN on channel 0
    AD1CON2bits.CHPS=0b11;  // important for 10 bit mode //unimplemented in 12-bit mode
    //AD1CON2bits.BUFS=x;   //indicates which buffer is currently written (only if BUFM=1)
    //AD1CON2bits.SMPI=1;     //!!!CHANGE HERE!!! Selects Increment Rate for DMA Addresses bits or number of sample/conversion operations per interrupt
                            // update, now only set  to 1 because we scan 2 channels
    
    AD1CON2bits.SMPI=0;     // changed to 0, because we sample only AN0 and need to increment after every conversion
    AD1CON2bits.BUFM=0;     //always fill buffer starting at address 0x00
    AD1CON2bits.ALTS=0;     //always use channel A and do not alternate

    
    
    // begin ADCON3 config
    
    AD1CON3bits.ADRC=0;     // use internal clock source (of dsPIC, not ADC's own clock)
    
    // Acc. to Table 31-46, timing requirements are (if AD1's Tad is set to minimal 117.5ns (for 12-bit op. mode), but set Tad = X*Tcy with ADCS):
    // at least 14*Tad = 1.65us for conversion time
    // at least 3*Tad = 0.4us for sampling time (configure SAMC based on this)
    
    AD1CON3bits.ADCS=0x06 ; //8-bits to derive ADC clock --> Conversion period set to (6+1) * Tcy = 7*Tcy = Tad = 7*37.5ns = 262.5ns
                            //Tad= TCY ? (ADCS<7:0> + 1)
                            // now that Tad = 7*Tcy, conversion time demands fulfilled 
    
    AD1CON3bits.SAMC=0x05;  //auto sample time bits, set sample time to 5*Tad = 5*7*Tcy = 35*37.5ns = 1.3us
                            //only valid when SSRC=0b111
    

    
    // begin ADCON4 config
    
    AD1CON4bits.DMABL=0b000;//<2:0>: Selects Number of DMA Buffer Locations per Analog Input bits

    //AD1CSSL (input scan select register)
    //AD1CSSL= 0b0000000000100001; //select the analog channel 0 and 5 !!!CHANGE HERE!!!
    AD1CSSL = 0b0000000000000001;    // only using AN0 for now
    
    // ---- actually doesn't matter for 12 bit operating mode, so commenting out:
    //AD1CHS123bits.CH123NA = 0b00; //negative input for S/H 123 is Vref -
    //AD1CHS123bits.CH123SA = 0b1 ; //sample channel 4 and 5  on S/h 2 and 3
    // ----
    
    
    // begin interrupt configuration
    
    IFS0bits.AD1IF = 0;     // clear interrupt flag in setup
    IEC0bits.AD1IE = 1;     // disable interrupt
    IPC3bits.AD1IP = 5;     // set priority to 5 (are we sure?)
    
}

void __attribute__((interrupt, no_auto_psv)) _ADC1Interrupt(void)
{
    IFS0bits.AD1IF=0; //reset the interrupt flag
    AD1CON1bits.ASAM=0; //stop the sampling
    // rest is handled in DMA interrupt in dma.c
}
