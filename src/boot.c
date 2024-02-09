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
    PLL_setup();
    IO_setup();
    DMA_initChannel4();
    ADC_setup1();
    PWM_setup();
    UART_setup1();
    switches_setup();
}