#include "boot.h"
#include <xc.h>
#include "oscillator.h"
#include "IOconfig.h"
#include "myPWM.h"
#include "serialComms.h"
#include "adc.h"
#include "dma.h"
#include "switches.h"

/**
 * Calls all the setup functions for the system.
 */
void setup(void) {
    setupOscillator();
    setupIO(); // configures inputs and outputs
    setupPWM();
    setupUART1();
    setupADC1();
    startADC1();
    setupSwitches();
    initDmaChannel4();
}