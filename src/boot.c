#include "boot.h"
#include <xc.h>
#include "oscillator.h"
#include "IOconfig.h"
#include "myPWM.h"
#include "serialComms.h"
#include "adc.h"
#include "dma.h"
/**
 * Calls all the setup functions for the system.
 */
void setup(void) {
    setupOscillator();
    setupIO(); // configures inputs and outputs
    setupPWM();
    setupUART1();
    setupADC1();
    initDmaChannel4();
    
    putsUART1("Oscillator configured.\n");
    putsUART1("IO setup.\n");
    putsUART1("PWM setup.\n");
    putsUART1("UART setup.\n");
    putsUART1("\n\nBoot complete\n");
    startADC1();
}

