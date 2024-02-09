/*
 * File:   PLL.h
 * Author: Johannes
 *
 * Created on November 29, 2023, 12:26 PM
 */

#ifndef PLL_H
#define PLL_H

#define FCY 26730000UL  // 7.3728 MHz * 16 / 2
#define SEVEN_MEG_OSC 1 // set to 1 if we use slow (7.3728 MHz) PLL and not 16 MHz

void PLL_Setup(void);

#endif /* PLL_H */
