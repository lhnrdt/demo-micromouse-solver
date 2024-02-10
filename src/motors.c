#include "motors.h"
#include "UART.h"
#include <stdint.h>

void motors_setVoltage(uint8_t actuatorId, float voltage)
{
    // Besides the actuator ID, the DC motors support 11-bit commands, which are transmitted over two bytes.
    // Therefore, sending a voltage command to a DC motor takes 3 bytes.
    // The first byte is the actuator ID
    // voltage = maxVoltage * (commandvalue / (2^bitsOfResolution - 1))
    // commandvalue = voltage / maxVoltage * (2^bitsOfResolution - 1))

    int commandValue = voltage / MOTOR1_MAX_V * ((1 << MOTOR1_BITS_OF_RESOLUTION) - 1);

    // split the commandValue into two bytes
    uint8_t commandValueMSB = commandValue & 0xFF;
    uint8_t commandValueLSB = (commandValue >> 8) & 0xFF;

    txUART1(actuatorId);
    txUART1(commandValueMSB);
    txUART1(commandValueLSB);
}
