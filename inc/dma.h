/*
 * File:   dma.h
 * Author:
 *
 * Created on June 13, 2019, 11:41 AM
 */

#ifndef DMA_H
#define DMA_H

#include <xc.h>

extern unsigned int DMA_adcData[32] __attribute__((space(dma)));

void DMA_initChannel4(void);

// add some defines to make accessing data more readable

#define DMA_IO_1 adcData[0]        // AN0
#define DMA_TEST_SENSOR adcData[1] // AN5

#endif /* DMA_H */
