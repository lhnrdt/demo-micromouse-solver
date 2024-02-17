/*
 * File:   PLL.h
 * Author: Johannes
 *
 * Created on November 29, 2023, 12:26 PM
 */

#ifndef PLL_H
#define PLL_H

// Needs to be defined for __delay_xx(), defined by libpic30.h to work
#define PLL_FREQUENCY 7372800UL // 7.3728Mhz

#if (PLL_FREQUENCY == 7372800UL)
#define FCY 39099744UL // FCY in Hz (39.99744 MIPS)
#else
#define FCY 40000000UL // FCY in Hz (40 MIPS)
#endif

void PLL_setup(void);

#endif /* PLL_H */
