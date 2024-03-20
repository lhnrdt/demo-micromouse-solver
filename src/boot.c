#include "boot.h"
#include "ADC.h"
#include "DMA.h"
#include "IO.h"
#include "PLL.h"
#include "PWM.h"
#include "QEI.h"
#include "UART.h"
#include "bluetooth.h"
#include "simulation.h"
#include "switches.h"
#include "globalTimer.h"

#include <xc.h>
#include "hBridge.h"
#include "motors.h"
#include "movement.h"
#include "state.h"
#include "world.h"

/**
 * Calls all the setup functions for the system.
 */
void boot_setup(void)
{
    PLL_setup();
    globalTimer_startGlobalTimekeeping();
    IO_setup();
    DMA_initADC1toDMA();
    // DMA_initUARTtoDMA();
    motors_init();
    movement_init();
    ADC_setup1();
    hBridge_setup();
    QEI_setup();
    UART_setup1();
    switches_setup();
    state_init();
    world_init();
    // bluetooth_setup();
    // simulation_requestReset(&UART_TX1);
}