#include "DMA.h"
#include "IO.h"
#include "cBuffer.h"
#include <stddef.h>
#include <stdint.h>

DMA_interruptCallback channel0Handler = NULL;
DMA_interruptCallback channel4Handler = NULL;

unsigned int DMA_adcData[SENSORS_N] __attribute__((space(dma)));

/*
 * Size needs to be double the amount of sensor values (2*8bit) in one measurement packet + SoT and EoT Byte
 * UART Mode needs to be configured to interrupt on every byte arriving
 *
 * While configuring UART reception, the DMA channel word size should be set to 16-bit. This
 * configures the DMA channel to read 16-bit from the UART module when data is available to be
 * read. The lower byte of the data represents the actual data byte received by the UART module.
 */
unsigned int DMA_UARTwriteBufferA[UART_DMA_BUFFER_SIZE] __attribute__((space(dma)));
unsigned int DMA_UARTwriteBufferB[UART_DMA_BUFFER_SIZE] __attribute__((space(dma)));
int DMA_UARTwritingBufferA = 1;

void DMA_initUARTtoDMA(void)
{
    // continuous ping-pong mode to always have one buffer to read from savely
    DMA0CON = DMA_DMACON_MASK(0, DMA_TRANSFER_SIZE_WORD, 0, 0, 1, DMA_AMODE_PERIPHERAL_INDIRECT, DMA_MODE_CONTINUOUS_PING_PONG);
    DMA0REQ = DMA_DMAREQ_MASK(0, DMA_IRQSEL_UART1RX);

    DMA0STA = (__builtin_dmaoffset(&(DMA_UARTwriteBufferA[0]))); // start address of DMA RAM A
    DMA0STB = (__builtin_dmaoffset(&(DMA_UARTwriteBufferB[0]))); // start address of DMA RAM B
    DMA0PAD = (volatile unsigned int)&U1RXREG;                   // address of peripheral sfr (0x0300)
    DMA0CNT = DMA_UART_TRIGGER_CNT;                              // buffer size (id, 2 bytes of data)

    // Interrupt settings
    IFS0bits.DMA0IF = 0;                 // Clear DMA interrupt flag
    IEC0bits.DMA0IE = 1;                 // enable interrupt to keep track of which buffer is being written to
    IPC1bits.DMA0IP = DMA_UART_PRIORITY; // set priority of interrupt

    DMA0CONbits.CHEN = 1; // enable channel
}

void DMA_initADC1toDMA(void)
{
    DMA4CON = DMA_DMACON_MASK(0, DMA_TRANSFER_SIZE_WORD, 0, 0, 1, DMA_AMODE_PERIPHERAL_INDIRECT, DMA_MODE_CONTINUOUS);
    DMA4REQ = DMA_DMAREQ_MASK(0, DMA_IRQSEL_ADC1);

    DMA4STA = (__builtin_dmaoffset(&(DMA_adcData[0]))); // start address of DMA RAM
    DMA4PAD = (volatile unsigned int)&ADC1BUF0;         // address of peripheral sfr (0x0300)
    DMA4CNT = DMA_ADC1_TRIGGER_CNT;

    // Interrupt settings
    IFS2bits.DMA4IF = 0;                 // Clear DMA interrupt
    IEC2bits.DMA4IE = 0;                 // disable interrupt
    IPC11bits.DMA4IP = DMA_ADC_PRIORITY; // set priority of interrupt

    DMA4CONbits.CHEN = 1; // enable channel
}

void DMA_registerChannel0Callback(DMA_interruptCallback callback)
{
    channel0Handler = callback;
    IEC0bits.DMA0IE = 1; // enable interrupt (if not already enabled)
}

void DMA_removeChannel0Callback(DMA_interruptCallback callback)
{
    channel0Handler = NULL;
}
void DMA_registerChannel4Callback(DMA_interruptCallback callback)
{
    channel4Handler = callback;
    IEC2bits.DMA4IE = 1; // enable interrupt (if not already enabled)
}

void DMA_removeChannel4Callback(DMA_interruptCallback callback)
{
    channel4Handler = NULL;
}

/**
 * DMA0 interrupt service routine
 */
void __attribute__((interrupt, auto_psv)) _DMA0Interrupt(void)
{
    IFS0bits.DMA0IF = 0;                              // Clear DMA interrupt
    DMA_UARTwritingBufferA = !DMA_UARTwritingBufferA; // keep track of which buffer is being written to
    if (channel0Handler != NULL) channel0Handler();   // call the callback
};

/**
 * DMA0 interrupt service routine
 */
void __attribute__((interrupt, auto_psv)) _DMA4Interrupt(void)
{
    IFS2bits.DMA4IF = 0; // Clear DMA interrupt
    if (channel4Handler != NULL) channel4Handler();
};
