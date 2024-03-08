#include "bluetooth.h"
#include "RN487x_CONST.h"
#include "UART.h"
#include "config.h"
#include "stdio.h"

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

void bluetooth_reboot(void)
{
    __delay_ms(DELAY_BEFORE_CMD);
    char rebootCommand[8];
    sprintf(rebootCommand, "%s%c", REBOOT, CR);
    UART_TX1String(rebootCommand);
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
    IO_LED4 = LEDON;
    bluetooth_setName("TurboRodent");
    bluetooth_setDefaultServices(DEVICE_INFO_SERVICE | UART_TRANSP_SERVICE);

    // bluetooth_createPrivateService("346864dc0fbc4aa48de3e6c0192bccdc");                                               // command service
    // bluetooth_createPrivateCharacteristic("feb35a9b555d47bbae37284513903a73", (WRITE_PROPERTY), 20);                  // command characteristic write
    // bluetooth_createPrivateCharacteristic("6cc067844b3145eeae5813d5d5d806c1", (READ_PROPERTY | NOTIFY_PROPERTY), 20); // command characteristic read

    // bluetooth_createPrivateService("81a8664033ac4bc98b97e1e34eaaa90e");                                                // sensor service
    // bluetooth_createPrivateCharacteristic("228f9b9960bd44409698aa4f200018bf", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic sensor left
    // bluetooth_createPrivateCharacteristic("4a0ef52c0a7f4d91abb12df52aba9ea2", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic sensor diag left
    // bluetooth_createPrivateCharacteristic("114ac0dfafd94206b9836424f57ea3ec", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic sensor front
    // bluetooth_createPrivateCharacteristic("7020e3afb9b24f4ea95eede735a5196c", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic sensor diag right
    // bluetooth_createPrivateCharacteristic("ddbae6d21d4445a8ac4c9388335f310f", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic sensor right
    // bluetooth_createPrivateCharacteristic("aa6cd66d3fd941e182d473ea33a489dd", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic encoder left
    // bluetooth_createPrivateCharacteristic("3d1f741889544658a61cdf0d0896e214", (WRITE_PROPERTY | NOTIFY_PROPERTY), 20); // sensor characteristic encoder right

    // bluetooth_saveToMemory();
    bluetooth_reboot();
    __delay_ms(500);
}

void bluetooth_writeToCharacteristic(unsigned int handle, char *data)
{
}

void bluetooth_readFromCharacteristic(unsigned int handle, char *data)
{
}
