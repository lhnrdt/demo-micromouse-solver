#include "boot.h"
#include "ADC.h"
#include "IO.h"
#include "PLL.h"
#include "PWM.h"
#include "UART.h"
#include "dma.h"
#include "switches.h"
#include <xc.h>

/**
 * Calls all the setup functions for the system.
 */
void boot_setup(void)
{
    PLL_Setup();
    IO_setup(); // configures inputs and outputs
    UART_setup1();
    ADC_setup1();
    ADC_start1();
    switches_setup();
    DMA_initChannel4();
}