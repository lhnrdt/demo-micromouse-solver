#include "bluetooth.h"
#include "RN487x_CONST.h"
#include "UART.h"
#include "config.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "PLL.h"
#include <libpic30.h>

unsigned int bluetooth_commandModeEnabled = 0;

void bluetooth_enterComandMode(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    UART_TX1String(ENTER_CMD);
    __delay_ms(DELAY_BEFORE_CMD);

    bluetooth_commandModeEnabled = 1;
}

void bluetooth_exitCommandMode(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    UART_TX1String(EXIT_CMD);
    bluetooth_commandModeEnabled = 0;
}

void bluetooth_enableEcho(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char echoCommand[8];
    sprintf(echoCommand, "%s%c", ECHO_ON, CR);
    UART_TX1String(echoCommand);
}

void bluetooth_setAdvertisementInterval(unsigned int interval)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char setAdvertismentIntervalCommand[16];
    sprintf(setAdvertismentIntervalCommand, "%s%04x%c", START_CUSTOM_ADV, interval, CR);
    UART_TX1String(setAdvertismentIntervalCommand);
}

void bluetooth_setConnectionParameters(unsigned int minInterval, unsigned int maxInterval, unsigned int latency, unsigned int timeout)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char setConnectionParametersCommand[32];
    sprintf(setConnectionParametersCommand, "%s%04x,%04x,%04x,%04x%c", SET_CONN_PARAM, minInterval, maxInterval, latency, timeout, CR);
    UART_TX1String(setConnectionParametersCommand);
}

void bluetooth_reboot(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char rebootCommand[8];
    sprintf(rebootCommand, "%s%c", REBOOT, CR);
    UART_TX1String(rebootCommand);
    __delay_ms(1000);
}

void bluetooth_factoryReset1(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char factoryResetCommand[8];
    sprintf(factoryResetCommand, "%s%c", FACTORY_RESET, CR);
    UART_TX1String(factoryResetCommand);
}

void bluetooth_factoryReset2(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char fullResetCommand[8];
    sprintf(fullResetCommand, "%s%c", FULL_RESET, CR);
    UART_TX1String(fullResetCommand);
}

void bluetooth_clearAllServices(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char clearAllServicesCommand[8];
    sprintf(clearAllServicesCommand, "%s%c", CLEAR_ALL_SERVICES, CR);
    UART_TX1String(clearAllServicesCommand);
}

void bluetooth_setDefaultServices(unsigned int servicesBitmap)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char setDefaultServicesCommand[16];
    sprintf(setDefaultServicesCommand, "%s%02x%c", SET_DEFAULT_SERVICES, servicesBitmap, CR);
    UART_TX1String(setDefaultServicesCommand);
}

void bluetooth_saveToMemory(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char saveToMemoryCommand[8];
    sprintf(saveToMemoryCommand, "%s%c", SAVE_TO_MEMORY, CR);
    UART_TX1String(saveToMemoryCommand);
}

void bluetooth_setBaudRate(char baudRateIdentifier)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char baudRateCommand[8];
    sprintf(baudRateCommand, "%s%c%c", SET_BAUD_RATE, baudRateIdentifier, CR);
    UART_TX1String(baudRateCommand);
}

void bluetooth_setName(char *name)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char setNameCommand[32];
    sprintf(setNameCommand, "%s%s%c", SET_DEVICE_NAME, name, CR);
    UART_TX1String(setNameCommand);
}

void bluetooth_createPrivateService(char *uuid)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char createServiceCommand[64];
    sprintf(createServiceCommand, "%s%s%c", DEFINE_SERVICE_UUID, uuid, CR);
    UART_TX1String(createServiceCommand);
}

void bluetooth_createPrivateCharacteristic(char *uuid, unsigned int properties, unsigned int size)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char createCharacteristicCommand[64];
    sprintf(createCharacteristicCommand, "%s%s,%02x,%02x%c", DEFINE_CHARACT_UUID, uuid, properties, size, CR);
    UART_TX1String(createCharacteristicCommand);
}

void bluetooth_setup(void)
{
    bluetooth_enterComandMode();
    //bluetooth_enableEcho();
    bluetooth_setName("TurboRodent");
    bluetooth_setDefaultServices(DEVICE_INFO_SERVICE);
    bluetooth_setAdvertisementInterval(40);
    bluetooth_setConnectionParameters(40, 40, 0, 42);
    bluetooth_createPrivateService("11bfac9460c14d388173363cc91c22eb");
    bluetooth_createPrivateCharacteristic("6cc067844b3145eeae5813d5d5d806c1", (WRITE_PROPERTY | WRITE_NO_RESP_PROPERTY | INDICATE_PROPERTY), 20);
    bluetooth_createPrivateCharacteristic("114ac0dfafd94206b9836424f57ea3ec", (WRITE_PROPERTY | WRITE_NO_RESP_PROPERTY), 20);
    bluetooth_createPrivateCharacteristic("feb35a9b555d47bbae37284513903a73", (NOTIFY_PROPERTY | WRITE_PROPERTY), 20);
    bluetooth_reboot();
    bluetooth_enterComandMode();
}

void bluetooth_writeString(char *data)
{
    char writeCommand[64] = {0}; // Make sure this is large enough
    int offset = sprintf(writeCommand, "%s0072,", WRITE_LOCAL_CHARACT);

    for (int i = 0; i < strlen(data) && i < 20; ++i)
    {
        offset += sprintf(writeCommand + offset, "%02X", (unsigned char)data[i]);
    }

    sprintf(writeCommand + offset, "%c", CR);
    UART_TX1String(writeCommand);
}

void bluetooth_writeByte(uint8_t data)
{
    __delay_ms(120);
    char writeCommand[32];
    sprintf(writeCommand, "%s0072,%02X%c", WRITE_LOCAL_CHARACT, data, CR);
    UART_TX1String(writeCommand);
}

void bluetooth_writeVisualizerPacket(uint8_t *data, size_t len)
{
    // start byte
    uint8_t packet[22] = {0x03};

    // data
    for (size_t i = 0; i < len; ++i)
    {
        packet[i + 1] = data[i];
    }

    // end byte
    packet[len + 1] = ~0x03;

    bluetooth_writeString((char *)packet);
}

void bluetooth_readFromCharacteristic(void)
{
    char readCommand[32];
    sprintf(readCommand, "%s0075%c", READ_LOCAL_CHARACT, CR);
    UART_TX1String(readCommand);
}
