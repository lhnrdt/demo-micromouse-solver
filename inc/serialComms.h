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
#ifndef __SERIALCOMMS_H__
#define __SERIALCOMMS_H__

#include <xc.h> // include processor files - each processor file is guarded.
#include <stddef.h> 
#include <stdint.h>

#define RX_BUFFER_SIZE 128 // size of the UART1 buffer

typedef void (*RXCallback)(int8_t *data, size_t length);
extern int8_t UART1RXBuffer[RX_BUFFER_SIZE]; // buffer for UART1
extern int UART1RXBufferIndex;               // index for UART1 buffer

/**
 * @brief Initializes UART1 for communication with the PC
 */
void setupUART1(void);

/**
 * @brief Registers a callback function to be called when a message is received
 */
void registerUART1RxCallback(RXCallback callback);

/**
 * @brief Registers a callback function to be called when a message is transmitted
*/
void registerUART1TxCallback(RXCallback callback);

/**
 * @brief Removes the callback function for when a message is received
 */
void removeUART1RxCallback(void);

/**
 * @brief Removes the callback function for when a message is transmitted
 */
void removeUART1RxCallback(void);

/**
 * @brief This function puts the data string to be transmitted into the transmit buffer (till NULL character)
 */
void txUART1string(char *buffer);

/**
 * @brief Transmit a byte through UART1
 */
void txUART1(int8_t data);

/**
 * @brief Transmit an array of bytes through UART1
 */
void txUART1byteArray(uint8_t *values, int length);
#endif /* __SERIALCOMMS_H__ */
