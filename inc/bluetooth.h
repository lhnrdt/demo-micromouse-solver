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

#include <stddef.h>
#include <stdint.h>

void bluetooth_enterComandMode(void);
void bluetooth_exitCommandMode(void);

void bluetooth_enableEcho(void);

void bluetooth_setAdvertisementInterval(unsigned int interval);
void bluetooth_setConnectionParameters(unsigned int minInterval, unsigned int maxInterval, unsigned int latency, unsigned int timeout);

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

void bluetooth_writeByte(uint8_t data);
void bluetooth_writeString(char *data);
void bluetooth_writeVisualizerPacket(uint8_t *data, size_t len);
void bluetooth_readFromCharacteristic(void);

#endif /* BLUETOOTH_H */
