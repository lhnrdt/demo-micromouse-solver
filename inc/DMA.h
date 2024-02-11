/*
 * File:   DMA.h
 * Author:
 *
 * Created on June 13, 2019, 11:41 AM
 */

#ifndef DMA_H
#define DMA_H

#include <xc.h>

#define RAW_SENSOR_BUFFER_SIZE 128

// define a callback function type for the DMA interrupt
typedef void (*DMA_interruptCallback)(void);

// ADC data buffer
extern unsigned int DMA_adcData[32] __attribute__((space(dma)));
extern unsigned int DMA_rawSimSensorData[RAW_SENSOR_BUFFER_SIZE] __attribute__((space(dma)));

/**
 * @brief Initializes the DMA module 0
 */
void DMA_initUARTtoDMA(void);

/**
 * @brief Initializes the DMA module 4
 */
void DMA_initADC1toDMA(void);

/**
 * @brief Registers a callback function for the DMA0 interrupt
 */
void DMA_registerChannel0Callback(DMA_interruptCallback callback);

/**
 * @brief Registers a callback function for the DMA4 interrupt
 */
void DMA_registerChannel4Callback(DMA_interruptCallback callback);

/**
 * @brief Removes a callback function for the DMA0 interrupt
 */
void DMA_removeChannel0Callback(DMA_interruptCallback callback);

/**
 * @brief Removes a callback function for the DMA4 interrupt
 */
void DMA_removeChannel4Callback(DMA_interruptCallback callback);

// add some defines to make accessing data more readable
#define DMA_IO_1 adcData[0]        // AN0
#define DMA_TEST_SENSOR adcData[1] // AN5

#endif /* DMA_H */
