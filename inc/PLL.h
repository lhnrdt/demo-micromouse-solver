/*
 * File:   PLL.h
 * Author: Johannes
 *
 * Created on November 29, 2023, 12:26 PM
 */

#ifndef PLL_H
#define PLL_H

#if (PLL_FREQUENCY == 7372800UL)
#define FCY 39940000UL // FCY in Hz (39.99744 MIPS)
#else
#define FCY 40000000UL // FCY in Hz (40 MIPS)
#endif

void PLL_setup(void);

#endif /* PLL_H */
