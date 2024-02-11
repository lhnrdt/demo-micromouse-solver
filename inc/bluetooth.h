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

/**
 * Initializes the bluetooth module to be used for communication
 * TODO: Implement the function
 */
void bluetooth_init(void);

/**
 * Sends data to the bluetooth module. This data can include status updates
 * to be sent to the pc.
 * TODO: Implement the function
 *
 * @param data The data to be sent
 */
void bluetooth_sendData(char *data);

/**
 * Receives data from the bluetooth module. This data can include commands
 * from the pc to be executed by the mouse.
 * TODO: Implement the function
 *
 * @return The data received
 */
char bluetooth_receiveData(void);

/**
 * Checks if data is available to be read from the bluetooth module
 * TODO: Implement the function
 */
bool bluetooth_isDataAvailable(void);

#endif /* BLUETOOTH_H */
