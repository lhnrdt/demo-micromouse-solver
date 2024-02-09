/*
 * File:   DMA.h
 * Author:
 *
 * Created on June 13, 2019, 11:41 AM
 */

#ifndef DMA_H
#define DMA_H

#include <xc.h>

// define a callback function type for the DMA interrupt
typedef void (*DMA_interruptCallback)(void);
extern unsigned int DMA_adcData[32] __attribute__((space(dma)));

void DMA_initChannel4(void);
void DMA_registerChannel4Callback(DMA_interruptCallback callback);
void DMA_removeChannel4Callback(DMA_interruptCallback callback);

// add some defines to make accessing data more readable

#define DMA_IO_1 adcData[0]        // AN0
#define DMA_TEST_SENSOR adcData[1] // AN5

#endif /* DMA_H */
