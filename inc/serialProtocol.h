/* 
 * File:   serialProtocol.h
 * Author: Johannes
 *
 * Created on November 29, 2023, 12:41 PM
 */

#ifndef SERIALPROTOCOL_H
#define	SERIALPROTOCOL_H

#include <xc.h>

/**
 * Processes a command received from the serial port.
 * @param command the command to process
 */
void processCommand(char* command);

#endif	/* SERIALPROTOCOL_H */

