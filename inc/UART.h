/* Microchip Technology Inc. and its subsidiaries.  You may use this software
 * and any derivatives exclusively with Microchip products.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
 * TERMS.
 */

/*
 * File:
 * Author:
 * Comments:
 * Revision history:
 */

// This is a guard condition so that contents of this file are not included
// more than once.
#ifndef UART_H
#define UART_H

#include "config.h"
#include "state.h"
#include "world.h"
#include <stddef.h>
#include <stdint.h>
#include <xc.h> // include processor files - each processor file is guarded.

typedef void (*RXCallback)(unsigned int registerContent);
extern int UART_completeIntReceived;

#define FRAME_MARKER 0x03
#define FRAME_END_MARKER ~FRAME_MARKER
#define VISUALIZER_FRAME_START 0x4C
#define ASCII_FRAME_START 0xF4

/**
 * @brief Initializes UART1 for communication with the PC
 */
void UART_setup1(void);

/**
 * @brief Registers a callback function to be called when a message is received
 */
void UART_registerRX1Callback(RXCallback callback);

/**
 * @brief Registers a callback function to be called when a message is transmitted
 */
void UART_registerTX1Callback(RXCallback callback);

/**
 * @brief Removes the callback function for when a message is received
 */
void UART_removeRX1Callback(void);

/**
 * @brief Removes the callback function for when a message is transmitted
 */
void UART_removeTX1Callback(void);

/**
 * @brief This function puts the data string to be transmitted into the transmit buffer (till NULL character)
 */
void UART_TX1String(char *buffer);

/**
 * @brief Transmit a sensor reading through UART1
 */
void UART1_TXsensorReading(int8_t sensorId, size_t sensorType, int value);

/**
 * @brief Transmit a byte through UART1
 */
void UART_TX1(int8_t byte);

/**
 * @brief Converts a 16bit int to a string like "00000001 01000000"
 */
void UART_intToBinaryString(unsigned short num, char *str);

/**
 * @brief Reads the DMA buffer and prints the data to the UART
 */
int UART_printDMABuffer(size_t UARTDMAbufferSize, unsigned short *DMA_UARTwriteBufferA);

/**
 * @brief Prints the sensor data to the UART
 */
void UART_printSensorData(void);

/**
 * @brief Sends a packet to the visualizer
 */
void UART_sendVisualizerPacket(uint8_t *bytes, size_t len);

/**
 * @brief Sends a long value through UART1
 */
void UART_TX1ULong(unsigned long value);

/**
 * @brief Sends a long value through UART1
 */
void UART_TX1Long(long value);

/**
 * @brief Sends a float value through UART1
 */
void UART_TX1Float(float value);

/**
 * @brief Sends an int value through UART1
 */
void UART_TX1Int(int value);

/**
 * @brief Sends an unsigned int value through UART1
 */
void UART_TX1UInt(unsigned int value);

/**
 * @brief Sends a debug status through UART1
 */
void UART_TX1SendDebugStatus(int8_t status);

/**
 * @brief Sends a debug status through UART1
 */
void UART_TX1World(Cell *(*world)[MAZE_SIZE], int cellX, int cellY, Direction direction);

/**
 * @brief Sends a clear screen command through UART1
 */
void UART_TX1ClearTerminal();

/**
 * @brief Sends a clear screen command through UART1
 */
void UART_TX1ClearVisualizer();

#endif /* UART_H */
