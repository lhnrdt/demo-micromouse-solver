/*
 * File:   DMA.h
 * Author:
 *
 * Created on June 13, 2019, 11:41 AM
 */

#ifndef DMA_H
#define DMA_H

#include <stdint.h> // for uint16_t
#include <xc.h>

// Peripheral IRQ number selectors
#define DMA_TRANSFER_SIZE_WORD 0
#define DMA_TRANSFER_SIZE_BYTE 1

// DMA channel operating mode
#define DMA_AMODE_REGISTER_INDIRECT_POST_INCREMENT 0b00
#define DMA_AMODE_REGISTER_INDIRECT_NO_POST_INCREMENT 0b01
#define DMA_AMODE_PERIPHERAL_INDIRECT 0b10

// DMA channel operating mode select
#define DMA_MODE_CONTINUOUS 0b00
#define DMA_MODE_ONE_SHOT 0b01
#define DMA_MODE_CONTINUOUS_PING_PONG 0b10
#define DMA_MODE_ONE_SHOT_PING_PONG 0b11

// DMA Peripheral IRQ number select
#define DMA_IRQSEL_UART1RX 0b0001011 // UART1RX - UART1 Receiver
#define DMA_IRQSEL_ADC1 0b0001101    // ADC1 - ADC1 Convert Done

/**
 * Generates a mask for the DMA control regsister.
 * @param CHEN Channel enable
 * @param SIZE Data transfer size (1=byte,0=word)
 * @param DIR Transfer direction (1=read RAM,write to Periph. 0= read from periph, write to RAM)
 * @param HALF Early block transfer complete interrupt (1=interrupt on half block transfer,0=int on full block transfer)
 * @param NULLW Null data write to peripheral mode (Null data write to peripheral as well as write ro RAM, 0=normal)
 * @param AMODE DMA channel operating mode
 * (2,3=Peripheral Indirect Addressing mode, 1=Register Indirect without Post-Increment mode, 0=Register Indirect with Post-Increment mode)
 * @param MODE DMA channel operating mode select (0=Continuous, Ping-Pong modes disabled, 2=continuous, ping-pong)
 */
#define DMA_DMACON_MASK(CHEN, SIZE, DIR, HALF, NULLW, AMODE, MODE) \
    ((CHEN << 15) | (SIZE << 14) | (DIR << 13) | (HALF << 12) | (NULLW << 11) | (AMODE << 8) | (MODE << 0))

/**
 * Generates a mask for the DMA request register.
 * @param FORCE Force DMA Transfer (1=single DMA transfer,0=automatic initiated by DMA request)
 * @param IRQSEL DMA Peripheral IRQ number select
 */
#define DMA_DMAREQ_MASK(FORCE, IRQSEL) \
    ((FORCE << 15) | (IRQSEL << 0))

// Sensor configuration
#define N_SENSORS 5
#define UART_DMA_BUFFER_SIZE 2 * N_SENSORS + 2        // 2 bytes per sensor value + 1 byte SoT + 1 byte EoT
#define DMA_UART_TRIGGER_CNT UART_DMA_BUFFER_SIZE - 1 // every trigger transfers 1 byte for UART Error flags + 1 byte of actual data - 1 (from datasheet)
#define DMA_ADC1_TRIGGER_CNT N_SENSORS - 1

// add some defines to make accessing data more readable

// picks the correct bytes out of the dma buffer
// buffer structure is like this, due to the way DMA transfers from UART
// [<0x00><SoT><0x00><msb0>, <0x00><lsb0>, <0x00><msb1>, <0x00><lsb1>, ..., <0x00><0xEoT>]
// so value0 is <msb0><lsb0> and so on..
#define COMBINE_MSB_LSB(array, x) (((array[2 * (x) + 1]) << 8) | (array[2 * (x) + 2] & 0x00FF))

// sensor values
#define DMA_IO_1 adcData[0]        // AN0
#define DMA_TEST_SENSOR adcData[1] // AN5
#define SIM_LEFT_SENSOR COMBINE_MSB_LSB(DMA_rawSimSensorData, 0)
#define SIM_RIGHT_SENSOR COMBINE_MSB_LSB(DMA_rawSimSensorData, 1)
#define SIM_FRONT_SENSOR COMBINE_MSB_LSB(DMA_rawSimSensorData, 2)
#define SIM_POS1CNT COMBINE_MSB_LSB(DMA_rawSimSensorData, 3) // absolute encoder1 count
#define SIM_POS2CNT COMBINE_MSB_LSB(DMA_rawSimSensorData, 4) // absolute encoder2 count

// define a callback function type for the DMA interrupt
typedef void (*DMA_interruptCallback)(void);

// ADC data buffer
extern unsigned int DMA_adcData[32] __attribute__((space(dma)));

extern unsigned int DMA_rawSimSensorData[UART_DMA_BUFFER_SIZE] __attribute__((space(dma)));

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

#endif /* DMA_H */
