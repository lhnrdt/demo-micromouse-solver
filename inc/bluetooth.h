/*
 * File:   bluetoothComms.h
 * Author: Johannes
 *
 * Provides functions for communicating with the bluetooth module. This includes
 * initializing the module, sending data to the module, receiving data from the
 * module, and checking if data is available to be read from the module.
 *
 * TODO: Implementation depends on the hardware being used.
 *
 * Created on December 6, 2023, 1:55 PM
 */

#ifndef BLUETOOTH_H
#define BLUETOOTH_H

void bluetooth_enterComandMode(void);
void bluetooth_exitCommandMode(void);

void bluetooth_reboot(void);

void bluetooth_factoryReset1(void);
void bluetooth_factoryReset2(void);

void bluetooth_clearAllServices(void);
void bluetooth_setDefaultServices(unsigned int servicesBitmap);

void bluetooth_saveToMemory(void);

void bluetooth_setBaudRate(char baudRateIdentifier);
void bluetooth_setName(char *name);

void bluetooth_createPrivateService(char *uuid);
void bluetooth_createPrivateCharacteristic(char *uuid, unsigned int properties, unsigned int size);

void bluetooth_setup(void);

void bluetooth_writeToCharacteristic(unsigned int handle, char *data);
void bluetooth_readFromCharacteristic(unsigned int handle, char *data);

#endif /* BLUETOOTH_H */
