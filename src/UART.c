
#include "UART.h"
#include "IO.h"
#include "PLL.h"
#include "config/config.h"
#include "protocol.h"
#include "world.h"

#include <libpic30.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <xc.h>

char UART_RXbuffer[UART_RXBUFFER_SIZE];
int UART_RXbufferIndex = 0;

TXCallback UART1TxCallback = NULL;

void UART_setup1(void)
{
    U1MODEbits.UARTEN = 0; // switch the uart off during set-up

    U1BRG = FCY / (16 * UART_BAUD_RATE) - 1; // baud rate register
    U1MODEbits.LPBACK = 0;                   // in loopback mode for test!
    U1MODEbits.LPBACK = 0;                   // in loopback mode for test!

    U1MODEbits.WAKE = 0; // do not wake up on serial port activity

    U1MODEbits.ABAUD = 0; // no auto baud rate detection
    U1MODEbits.PDSEL = 0; // select 8 bits data, no parity
    U1MODEbits.STSEL = 0; // one stop bit
    U1MODEbits.BRGH = 0;  // No High Speed Mode

    IFS0bits.U1RXIF = 0; // reset the receive interrupt flag
    IFS0bits.U1TXIF = 0; // reset the transmission interrupt flag

    IPC2bits.U1RXIP = UART1_RX_PRIORITY; // set the RX interrupt priority
    IPC3bits.U1TXIP = UART1_TX_PRIORITY; // set the TX interrupt priority

    U1STAbits.URXISEL = 0b00; // generate a receive interrupt after one byte

    IEC0bits.U1RXIE = 1; // enable the receive interrupt
    IEC0bits.U1TXIE = 0; // disable the transmit interrupt

    // FINALLY,
    U1MODEbits.UARTEN = 1; // switch the uart on
    U1MODEbits.UARTEN = 1; // switch the uart on
    U1STAbits.UTXEN = 1;   // enable the transmission of data NOTE: this sends a <0x00> byte
    //  U1MODE = 0x8000; /* Reset UART to 8-n-1, alt pins, and enable */
    //	U1STA  = 0x0440; /* Reset status register and enable TX & RX*/
}

void UART_registerTX1Callback(TXCallback callback)
{
    IEC0bits.U1TXIE = 1; // enable the transmit interrupt
    UART1TxCallback = callback;
}

void UART_removeTX1Callback(void)
{
    IEC0bits.U1TXIE = 0; // disable the transmit interrupt
    UART1TxCallback = NULL;
}

int UART_completeIntReceived = 1;

/**
 * Interrupt service routine for UART1 receive interrupt. Currently configured to trigger on every received byte.
 */
void __attribute__((interrupt, no_auto_psv)) _U1RXInterrupt(void)
{

    IFS0bits.U1RXIF = 0; // clear the interrupt flag

    unsigned int rxData = U1RXREG; // read the received byte
    char rxChar = (char)rxData;

    if (UART_RXbufferIndex < UART_RXBUFFER_SIZE)
    {
        if (rxChar == '\n' || rxChar == '\r')
        { // complete command received
            if (UART_RXbufferIndex == 0) return;
            UART_RXbuffer[UART_RXbufferIndex++] = '\0'; // null terminate the string
            protocol_executeCommand(UART_RXbuffer);
            UART_RXbufferIndex = 0;
        }
        else
        {
            UART_RXbuffer[UART_RXbufferIndex++] = rxChar;
        }
    }
    else
    {
        // buffer overflow
        UART_RXbufferIndex = 0;
    }

    // we should also clear the overflow bit if it has been set (i.e. if we were to slow to read out the fifo)
    U1STAbits.OERR = 0; // we reset it all the time
                        // some notes on this from the data sheet
                        /*
                        If the FIFO is full (four characters) and a fifth character is fully received into the UxRSR register,
                        the overrun error bit, OERR (UxSTA<1>), will be set. The word in UxRSR will be kept, but further
                        transfers to the receive FIFO are inhibited as long as the OERR bit is set. The user must clear
                        the OERR bit in software to allow further data to be received.
                        If it is desired to keep the data received prior to the overrun, the user should first read all five
                        characters, then clear the OERR bit. If the five characters can be discarded, the user can simply
                        clear the OERR bit. This effectively resets the receive FIFO and all prior received data is lost.
                    
                        The data in the receive FIFO should be read prior to clearing the OERR bit. The
                        FIFO is reset when OERR is cleared, which causes all data in the buffer to be lost.
                        */
}

/**
 * Interrupt service routine for UART1 transmit interrupt.
 */
void __attribute__((interrupt, no_auto_psv)) _U1TXInterrupt(void)
{
    IFS0bits.U1TXIF = 0;
}

void UART_TX1ClearTerminal()
{
    UART_TX1(FRAME_MARKER);
    UART_TX1(ASCII_FRAME_START);
    UART_TX1Int(1);
    UART_TX1(0x7E);
    UART_TX1(FRAME_END_MARKER);
}

void UART_TX1ClearVisualizer()
{
    UART_TX1(FRAME_MARKER);
    UART_TX1(ASCII_FRAME_START);
    UART_TX1Int(1);
    UART_TX1(0x7F);
    UART_TX1(FRAME_END_MARKER);
}

void UART_TX1String(char *buffer)
{
    UART_TX1(FRAME_MARKER);      // Start of frame
    UART_TX1(ASCII_FRAME_START); // Type of frame

    // Calculate the size of the buffer
    unsigned int size = 0;
    while (*(buffer + size) != '\0') size++;

    UART_TX1UInt(size); // Size of transmission

    char *temp_ptr = (char *)buffer;

    /* transmit till NULL character is encountered */

    if (U1MODEbits.PDSEL == 3) /* check if TX is 8bits or 9bits */
    {
        while (*buffer != '\0')
        {
            while (U1STAbits.UTXBF) {} /* wait if the buffer is full */
            U1TXREG = *buffer++;       /* transfer data word to TX reg */
        }
    }
    else
    {
        while (*temp_ptr != '\0')
        {
            while (U1STAbits.UTXBF) {} /* wait if the buffer is full */
            U1TXREG = *temp_ptr++;     /* transfer data byte to TX reg */
        }
    }
    UART_TX1(FRAME_END_MARKER); // End of frame
}

void UART_TX1(int8_t byte)
{
    while (U1STAbits.UTXBF) {} /* wait if the buffer is full */
    U1TXREG = byte;            /* transfer data byte to TX reg */
}

void UART_sendVisualizerPacket(uint8_t *bytes, size_t len)
{

    for (size_t i = 0; i < len; i++)
    {
        while (U1STAbits.UTXBF) {} /* wait if the buffer is full */
        U1TXREG = *bytes++;        /* transfer data word to TX reg */
    }
}

void UART_TX1Long(long value)
{
    // send each byte of the long
    for (size_t i = 0; i < sizeof(long); i++)
    {
        UART_TX1(value >> (i * 8));
    }
}
void UART_TX1ULong(unsigned long value)
{
    // send each byte of the long
    for (size_t i = 0; i < sizeof(unsigned long); i++)
    {
        UART_TX1(value >> (i * 8));
    }
}

void UART_TX1Float(float value)
{

    unsigned long *p = (unsigned long *)&value;
    UART_TX1ULong(*p);
}

void UART_TX1Int(int value)
{
    // send each byte of the int
    for (size_t i = 0; i < sizeof(int); i++)
    {
        UART_TX1(value >> (i * 8));
    }
}

void UART_TX1UInt(unsigned int value)
{
    // send each byte of the int
    for (size_t i = 0; i < sizeof(unsigned int); i++)
    {
        UART_TX1(value >> (i * 8));
    }
}

void UART_TX1World(Cell *(*world)[MAZE_SIZE], int cellX, int cellY, Direction direction, bool displayDistanceToGoal)
{
    return;
    char stringBuffer[(MAZE_SIZE * 4 + 2) * (MAZE_SIZE * 4 + 2)]; // 4 characters per cell, plus 1 for the last pin, plus 1 for the newline, plus 1 for the null terminator
    size_t writePos = 0;

    for (int y = 0; y < MAZE_SIZE; y++)
    {
        // First, handle the north walls for the current row of cells
        for (int x = 0; x < MAZE_SIZE; x++)
        {
            stringBuffer[writePos++] = UART_MAZE_PIN_CHAR;
            sprintf(stringBuffer + writePos, world[y][x]->north ? UART_MAZE_HWALL_CHARS : UART_MAZE_NO_HWALL_CHARS);
            writePos += 3;
        }
        stringBuffer[writePos++] = UART_MAZE_PIN_CHAR;
        stringBuffer[writePos++] = '\n'; // Newline character for UART transmission

        // Next, handle the west walls, the spaces, and the distance for the current row of cells
        for (int x = 0; x < MAZE_SIZE; x++)
        {
            stringBuffer[writePos++] = world[y][x]->west ? UART_MAZE_VWALL_CHAR : UART_MAZE_NO_VWALL_CHAR;
            if (y == cellX && x == cellY && cellX >= 0 && cellY >= 0)
            {
                switch (direction)
                {
                case NORTH:
                    sprintf(stringBuffer + writePos, " ^ ");
                    break;
                case EAST:
                    sprintf(stringBuffer + writePos, " > ");
                    break;
                case SOUTH:
                    sprintf(stringBuffer + writePos, " v ");
                    break;
                case WEST:
                    sprintf(stringBuffer + writePos, " < ");
                    break;
                }
                writePos += 3;
                continue;
            }

            Cell *cell = world[y][x];

            unsigned int distance = displayDistanceToGoal ? cell->distanceToGoal : cell->distanceToStart;

            if (distance <= 999)
            {
                if (distance < 10)
                {
                    sprintf(stringBuffer + writePos, " %u ", distance); // Use exactly 3 spaces for the number
                }
                else if (distance < 100)
                {
                    sprintf(stringBuffer + writePos, " %u", distance); // Use exactly 3 spaces for the number
                }
                else
                {
                    sprintf(stringBuffer + writePos, "%u", distance); // Use exactly 3 spaces for the number
                }
            }
            else
            {
                sprintf(stringBuffer + writePos, "inf"); // Use exactly 3 spaces for the number
            }
            writePos += 3;
        }

        stringBuffer[writePos++] = world[y][MAZE_SIZE - 1]->east ? UART_MAZE_VWALL_CHAR : UART_MAZE_NO_VWALL_CHAR;
        stringBuffer[writePos++] = '\n'; // Newline character for UART transmission
    }

    // Finally, handle the south walls for the last row
    for (int x = 0; x < MAZE_SIZE; x++)
    {
        stringBuffer[writePos++] = UART_MAZE_PIN_CHAR;
        sprintf(stringBuffer + writePos, world[MAZE_SIZE - 1][x]->south ? UART_MAZE_HWALL_CHARS : UART_MAZE_NO_HWALL_CHARS);
        writePos += 3;
    }
    stringBuffer[writePos++] = UART_MAZE_PIN_CHAR;
    stringBuffer[writePos++] = '\n'; // Newline character for UART transmission
    stringBuffer[writePos++] = '\0'; // Null-terminate the string
    UART_TX1String(stringBuffer);
}

// void UART_TX1Path(Path *path)
// {
//     char stringBuffer[256]; // 4 characters per cell, plus 1 for the last pin, plus 1 for the null terminator
//     size_t writePos = 0;

//     PathNode *currentNode = path->rear;
//     while (currentNode != NULL)
//     {
//         sprintf(stringBuffer + writePos, "(%d, %d) -> ", currentNode->cell->posX, currentNode->cell->posY);
//         writePos += 10;
//         currentNode = currentNode->prev;
//     }
//     // new line
//     stringBuffer[writePos++] = '\n';
//     stringBuffer[writePos++] = '\0'; // Null-terminate the string
//     UART_TX1String(stringBuffer);
// }
