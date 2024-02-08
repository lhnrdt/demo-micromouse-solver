#include "motorControls.h"
#include "serialComms.h"
#include <stdint.h>

int motor1bitsOfResolution = 10;
int motor1maxVoltage = 6;

void setMotorVoltage(uint8_t actuatorId, float voltage)
{
    // Besides the actuator ID, the DC motors support 11-bit commands, which are transmitted over two bytes.
    // Therefore, sending a voltage command to a DC motor takes 3 bytes.
    // The first byte is the actuator ID
    // voltage = maxVoltage * (commandvalue / (2^bitsOfResolution - 1))
    // commandvalue = voltage / maxVoltage * (2^bitsOfResolution - 1)

    int commandValue = voltage / motor1maxVoltage * ((1 << motor1bitsOfResolution) - 1);

    // split the commandValue into two bytes
    uint8_t commandValueLow = commandValue & 0xFF;
    uint8_t commandValueHigh = (commandValue >> 8) & 0xFF;

    txUART1(actuatorId);
    txUART1(commandValueLow);
    txUART1(commandValueHigh);
}