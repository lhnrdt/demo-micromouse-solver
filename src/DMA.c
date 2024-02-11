#include "DMA.h"
#include "IO.h"
#include "cBuffer.h"
#include <stddef.h>

DMA_interruptCallback channel0Handler = NULL;
DMA_interruptCallback channel4Handler = NULL;

unsigned int DMA_adcData[32] __attribute__((space(dma)));
int8_t DMA_rawSimSensorData[RAW_SENSOR_BUFFER_SIZE] __attribute__((space(dma)));

/**
 * Generates a mask for the DMA control register.
 * @param CHEN Channel enable
 * @param SIZE Data transfer size (1=byte,0=word)
 * @param DIR Transfer direction (1=read RAM,write to Periph. 0= read from periph, write to RAM)
 * @param HALF Early block transfer complete interrupt (1=interrupt on half block transfer,0=int on full block transfer)
 * @param NULLW Null data write to peripheral mode (Null data write to peripheral as well as write ro RAM, 0=normal)
 * @param AMODE DMA channel operating mode (2,3=Peripheral Indirect Addressing mode, 1=Register Indirect without Post-Increment mode, 0=Register Indirect with Post-Increment mode)
 * @param MODE DMA channel operating mode select (0=Continuous, Ping-Pong modes disabled, 2=continuous, ping-pong)
 * @return The mask
 */
int16_t getDMACON_mask(int CHEN, int SIZE, int DIR, int HALF, int NULLW, int AMODE, int MODE)
{
    return (CHEN << 15) | (SIZE << 14) | (DIR << 13) | (HALF << 12) | (NULLW << 11) | (AMODE << 8) | (MODE << 0);
}

/**
 * Generates a mask for the DMA request register.
 * @param FORCE Force DMA Transfer (1=single DMA transfer,0=automatic initiated by DMA request)
 * @param IRQSEL DMA Peripheral IRQ number select
 * @return The mask
 */
int16_t getDMAREQ_mask(int FORCE, int IRQSEL)
{
    return (FORCE << 15) | (IRQSEL << 0);
}

void DMA_initUARTtoDMA(void)
{
    DMA0CON = getDMACON_mask(0, 1, 0, 0, 1, 0b10, 0);
    DMA0REQ = getDMAREQ_mask(0, 0b0001011); // 0001011 = UART1RX - UART1 Receiver

    DMA0STA = (__builtin_dmaoffset(&(DMA_rawSimSensorData[0]))); // start address of DMA RAM
    DMA0PAD = (volatile unsigned int)&U1RXREG;                   // address of peripheral sfr (0x0300)
    DMA0CNT = RAW_SENSOR_BUFFER_SIZE - 1;                        // buffer size (id, 2 bytes of data)
    // Interrupt settings
    IFS0bits.DMA0IF = 0; // Clear DMA interrupt
    IEC0bits.DMA0IE = 0; // disable interrupt
    IPC1bits.DMA0IP = 6; // set priority of interrupt

    DMA0CONbits.CHEN = 1; // enable channel
}

void DMA_initADC1toDMA(void)
{
    DMA4CON = getDMACON_mask(0, 0, 0, 0, 1, 0b10, 0);
    DMA4REQ = getDMAREQ_mask(0, 0b0001101); // 0001101 = ADC1 - ADC1 Convert Done

    DMA4STA = (__builtin_dmaoffset(&(DMA_adcData[0]))); // start address of DMA RAM
    DMA4PAD = (volatile unsigned int)&ADC1BUF0;         // address of peripheral sfr (0x0300)
    DMA4CNT = 1;                                        // we have 2 a2d  s/h channels for  measurement !!!CHANGE HERE!!!

    // Interrupt settings
    IFS2bits.DMA4IF = 0;  // Clear DMA interrupt
    IEC2bits.DMA4IE = 0;  // disable interrupt
    IPC11bits.DMA4IP = 5; // set priority of interrupt

    DMA4CONbits.CHEN = 1; // enable channel
}

void DMA_registerChannel0Callback(DMA_interruptCallback callback)
{
    channel0Handler = callback;
    IEC0bits.DMA0IE = 1; // enable interrupt
}

void DMA_removeChannel0Callback(DMA_interruptCallback callback)
{
    channel0Handler = NULL;
    IEC0bits.DMA0IE = 0; // disable interrupt
}
void DMA_registerChannel4Callback(DMA_interruptCallback callback)
{
    channel4Handler = callback;
    IEC2bits.DMA4IE = 1; // enable interrupt
}

void DMA_removeChannel4Callback(DMA_interruptCallback callback)
{
    channel4Handler = NULL;
    IEC2bits.DMA4IE = 0; // disable interrupt
}

/**
 * DMA0 interrupt service routine
 */
void __attribute__((interrupt, auto_psv)) _DMA0Interrupt(void)
{
    IFS0bits.DMA0IF = 0; // Clear DMA interrupt
    if (channel0Handler != NULL) channel0Handler();
};

/**
 * DMA0 interrupt service routine
 */
void __attribute__((interrupt, auto_psv)) _DMA4Interrupt(void)
{
    IFS2bits.DMA4IF = 0; // Clear DMA interrupt
    if (channel4Handler != NULL) channel4Handler();
};
