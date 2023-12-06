/*
 * File:   LEDcontrol.c
 * Author: 
 * 
 * @file LEDcontrol.c
 * @brief LED Control Module
 * 
 * This module provides functions for controlling LEDs.
 *
 *
 * Created on November 15, 2023, 2:46 PM
 */

#include "LEDcontrol.h"
#include "myPWM.h"
#include "switches.h"
#include <math.h>
#include <stdint.h>
#include "xc.h"

// functions to set and get the state of the LEDs

void setLED4(int state) {
    LATBbits.LATB15 = state;
}

void setLED5(int state) {
    LATBbits.LATB14 = state;
}

void setLED6(int state) {
    LATBbits.LATB13 = state;
}

void setLED7(int state) {
    LATBbits.LATB12 = state;
}

int getLED4(void) {
    return PORTBbits.RB15;
}

int getLED5(void) {
    return PORTBbits.RB14;
}

int getLED6(void) {
    return PORTBbits.RB13;
}

int getLED7(void) {
    return PORTBbits.RB12;
}

// arrays of function pointers to set and get the state of a specific LED
void (*setLED[])(int) = {setLED4, setLED5, setLED6, setLED7};
int (*getLED[])(void) = {getLED4, getLED5, getLED6, getLED7};

// brightness value presets
float brightnessValues[] = {.1, .5, .75, 1.0};
const unsigned int nBrightnessValues = 4;



/**
 * 
 * This function sets the state of the LEDs according to the state parameter.
 * 
 * @param state The state of the LEDs to set.
 * @return void
 */
void setLEDsState(uint16_t state) {
    // Clear the LED bits in LATB
    LATB &= ~(LED4_MASK | LED5_MASK | LED6_MASK | LED7_MASK);

    // Set the LED bits according to the state
    LATB |= (state & (LED4_MASK | LED5_MASK | LED6_MASK | LED7_MASK));
}

/**
 * 
 * This function returns the state of the LEDs.
 * 
 * @return The state of the LEDs.
 */
uint16_t getLEDsState(void) {
    return PORTB;
}

/**
 *  This function turns on the next LED in the sequence and turns off the current LED.
*/
void nextLED(void) {
    static unsigned int currentLED = 0;
    static int increasing = 1;

    setLED[currentLED](LEDOFF); // Turn off the current LED

    if (increasing) {
        if (currentLED + 1 == nLEDs) {
            increasing = 0;
            currentLED--;
        } else {
            currentLED++;
        }
    } else {
        if (currentLED == 0) {
            increasing = 1;
            currentLED++;
        } else {
            currentLED--;
        }
    }

    setLED[currentLED](LEDON); // Turn on the new current LED
}

/**
 * 
 * Counts from 0 to 15 in binary and sets the LEDs to the new count.
 * 
 * @return void
 */
void nextBinary(void) {
    uint16_t currentCount = getLEDsState();
    currentCount = ~currentCount; // invert the current count
    currentCount >>= 12; // shift the count to the right by 12 bits
    currentCount += 1; // add 1 to the count
    if (currentCount > 0b0000000000001111) currentCount = 0; // if the count requires more than 4 bits reset the count
    currentCount <<= 12; // shift the count back to the left by 12 bits
    currentCount = ~currentCount; // invert the count again
    setLEDsState(currentCount); // set the LEDs to the new count
}

/**
 * 
 * This function handles the brightness of LED5 by looping through the brightnessValues array
 * and setting the duty cycle of the PWM module to the current value.
 * 
 * Note: The function is only called every 5 seconds.
 * 
 * @return void
*/
void handleLED5Brightness(void) {
    static unsigned int currentBrightnessValueIndex = 0;
    static const unsigned int SECONDS = 5;
    static unsigned int tenMSpassed = 0;
    tenMSpassed++;
    if (tenMSpassed >= SECONDS * 100) {
        tenMSpassed = 0;
        setDC1(brightnessValues[currentBrightnessValueIndex]);
        if (currentBrightnessValueIndex + 1 >= nBrightnessValues) {
            currentBrightnessValueIndex = 0;
        } else {
            currentBrightnessValueIndex++;
        }
    }

}

/**
 * Modulates the brightness of LED5 with a 1 Hz sine wave if called every 10ms.
*/
void handle1HzSinWave10MSStep(void) {
    static unsigned int currentStep = 0;
    static const unsigned int STEP_SIZE = 10;
    static const unsigned int HZ = 1;
    
    // get the value of the sin wave at the current step
    float sinValue = sin(2 * M_PI * currentStep * STEP_SIZE/1000 * HZ);
    // normalize to 0-1
    sinValue = (sinValue + 1) / 2;
    // set the duty cycle to the sin value
    setDC1(sinValue);
    if (currentStep == 100) currentStep = 1;
    else currentStep++;
}

/**
 * Loops through the brightnessValues array on SW1 button press.
*/
void loopNextLED5Brightness(void) {
    // every time the function is called return the next value from the brightnessValues array
    // if the last value is reached invert the direction of the loop
    static unsigned int currentBrightnessValueIndex = 0;
    static unsigned int increasing = 1;
    if (increasing) {
        if (currentBrightnessValueIndex + 1 == nBrightnessValues) {
            increasing = 0;
            setDC1(brightnessValues[--currentBrightnessValueIndex]);
        } else {
            setDC1(brightnessValues[++currentBrightnessValueIndex]);
        }
    } else {
        if (currentBrightnessValueIndex == 0) {
            increasing = 1;
            setDC1(brightnessValues[++currentBrightnessValueIndex]);
        } else {
            setDC1(brightnessValues[--currentBrightnessValueIndex]);
        }
    }
}

/**
 * Handles the SW1 button press by debouncing the button and calling the function passed as a parameter.
*/
void handleSW1Pressed(void) {
    debounceSW1(loopNextLED5Brightness);
}