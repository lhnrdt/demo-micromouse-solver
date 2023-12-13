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

#ifndef BLUETOOTHCOMMS_H
#define	BLUETOOTHCOMMS_H

/**
 * Initializes the bluetooth module to be used for communication
 * 
 */
void initBluetooth(void);

/**
 * Sends data to the bluetooth module. This data can include status updates
 * to be sent to the pc.
 * 
 * @param data The data to be sent
 */
void sendData(char *data);

/**
 * Receives data from the bluetooth module. This data can include commands
 * from the pc to be executed by the mouse.
 * 
 * @return The data received
 */
char* receiveData(void);


/**
 * Checks if data is available to be read from the bluetooth module
*/
bool isDataAvailable(void);

#endif	/* BLUETOOTHCOMMS_H */

