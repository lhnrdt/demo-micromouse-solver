/*
 * File:   PLL.h
 * Author: Johannes
 *
 * Created on November 29, 2023, 12:26 PM
 */

#ifndef PLL_H
#define PLL_H

#define SEVEN_MEG_OSC 1 // 1 := 7.3728 Mhz Crystal, 0 := 16Mhz Crystal
#define FCY 26666666UL  // FCY in Hz

/**
 * Needs to be defined for __delay_xx(), defined by libpic30.h to work
 */
#if SEVEN_MEG_OSC
#define PLL_FREQUENCY 7372800UL // 7.3728Mhz
#else
#define PLL_FREQUENCY 16000000UL // 16Mhz
#endif

void PLL_Setup(void);

#endif /* PLL_H */
