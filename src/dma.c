#include "dma.h"
#include "IO.h"
#include "cBuffer.h"

unsigned int DMA_adcData[32] __attribute__((space(dma)));
unsigned int UART1rawSensorBuffer[48] __attribute__((space(dma)));

// cBuffers for sensors
cBuffer sensor0Buffer;
cBuffer sensor1Buffer;
cBuffer sensor2Buffer;

// DMA

int16_t __getDMACON_mask(int CHEN, int SIZE, int DIR, int HALF, int NULLW, int AMODE, int MODE)
{
    int16_t mask = 0x00;
    mask |= (CHEN << 15);  // Enable channel
    mask |= (SIZE << 14);  // Data transfer size (1=byte,0=word)
    mask |= (DIR << 13);   // Transfer direction (1=read RAM,write to Periph. 0= read from periph, write to RAM)
    mask |= (HALF << 12);  // Early block transfer complete interrupt (1=interrupt on half block transfer,0=int on full block transfer)
    mask |= (NULLW << 11); // Null Data write to peripheral mode (Null data write to peripheral as well as write ro RAM, 0=normal)
    mask |= (AMODE << 8);  // DMA channel operating mode	2,3=Peripheral Indirect Addressing mode, 1=Register Indirect without Post-Increment mode, 0=Register Indirect with Post-Increment mode
    mask |= (MODE);        // DMA channel opering mode select 0=Continuous, Ping-Pong modes disabled, 2=continuous, ping-pong
    return mask;
}

int16_t __getDMAREQ_mask(int FORCE, int IRQSEL)
{
    int16_t mask = 0x00;
    mask |= (FORCE << 15); // Force DMA Transfer (1=single DMA transfer,0=automatic initiated by DMA request)
    mask |= (IRQSEL);      // DMA Peripheral IRQ number select (ADC1)
    return mask;
}

void DMA_initChannel4(void)
{

    // DMA4CON		= 0x;
    DMA4CON = __getDMACON_mask(0, 0, 0, 0, 1, 0b10, 0);
    DMA4REQ = __getDMAREQ_mask(0, 13);

    DMA4STA = (__builtin_dmaoffset(&(DMA_adcData[0]))); // start address of DMA RAM
    DMA4PAD = (volatile unsigned int)&ADC1BUF0;         // address of peripheral sfr (0x0300)
    DMA4CNT = 1;                                        // we have 2 a2d  s/h channels for  measurement !!!CHANGE HERE!!!

    // Interrupt settings
    IFS2bits.DMA4IF = 0;  // Clear DMA interrupt
    IEC2bits.DMA4IE = 0;  // disable interrupt
    IPC11bits.DMA4IP = 5; // set priority of interrupt

    DMA4CONbits.CHEN = 1; // enable channel
}

void DMA_initUART1SensorBuffer(void)
{
    DMA0CON = __getDMACON_mask(0, 0, 0, 0, 1, 0b10, 0);
    DMA0REQ = __getDMAREQ_mask(0, 0);

    DMA0STA = (__builtin_dmaoffset(&(UART1rawSensorBuffer[0]))); // start address of DMA RAM
    DMA0PAD = (volatile unsigned int)&U1RXREG;                   // address of peripheral sfr (0x0300)
    DMA0CNT = 1;                                                 // write byte by byte
}

void __attribute__((interrupt, auto_psv)) _DMA4Interrupt(void)
{
    IFS2bits.DMA4IF = 0; // Clear DMA interrupt
};
