/*
 * File:   boot.h
 * Author: Johannes
 *
 * Created on November 29, 2023, 11:49 AM
 */

#ifndef BOOT_H
#define BOOT_H

#include <xc.h>

/**
 * Calls all the setup functions for the system.
 */
void boot_setup(void);

void boot_reset(void);

#endif /* BOOT_H */
