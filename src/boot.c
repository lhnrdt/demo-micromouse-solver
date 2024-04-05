#include "boot.h"
#include "ADC.h"
#include "DMA.h"
#include "IO.h"
#include "PLL.h"
#include "PWM.h"
#include "QEI.h"
#include "UART.h"
#include "bluetooth.h"
#include "globalTimer.h"
#include "hBridge.h"
#include "motors.h"
#include "movement.h"
#include "protocol.h"
#include "state.h"
#include "switches.h"
#include "world.h"

#include <libpic30.h>
#include <xc.h>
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
    protocol_init();
    UART_TX1String("\n\n\n--- BOOTING --\n");
    // bluetooth_setup();
}

void boot_reset(void)
{
    IO_LED_RED = 1;
    IPC3bits.U1TXIP = 7;       // Set UART1 TX interrupt priority to 7 since this is the only thing that matters now
    while (U1STAbits.UTXBF) {} // wait for the transmit buffer to empty
    // Reset the system
    __asm__("reset");
}