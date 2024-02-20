#include "hBridge.h"
#include "PWM.h"


/**
 * @brief Sets up the h-bridge for controlling the motor.
 * 
 * This function initializes the necessary pins and registers
 * to configure the h-bridge for motor control.
 */
void hBridge_setup()
{
    PWM_setup();
    HB_A_IN_1 = 0;
    HB_A_IN_2 = 0;
    HB_B_IN_1 = 0;
    HB_B_IN_2 = 0;
    HB_STB = 0;
}

/**
 * @brief Puts the h-bridge in standby mode.
 * 
 * This function puts the h-bridge in standby mode, effectively
 * disabling the motors.
 */
void hBridge_standby()
{
    HB_STB = 0;
}

/**
 * @brief Sets the voltage for motor 1.
 * 
 * This function sets the voltage for motor 1 and sets the PWM duty cycle
 * 
 * @param voltage The voltage for motor 1.
 */
void hBridge_setMotor1(float voltage)
{
    HB_STB = 1;
    if(voltage > 0){
        HB_A_IN_1 = 1;
        HB_A_IN_2 = 0;
        PWM_setDC(HB_A_PWM, voltage / HB_MOTOR_VOLTAGE);
    } else if(voltage < 0){
        HB_A_IN_1 = 0;
        HB_A_IN_2 = 1;
        PWM_setDC(HB_A_PWM, -voltage / HB_MOTOR_VOLTAGE);
    } else {
        HB_A_IN_1 = 0;
        HB_A_IN_2 = 0;
        PWM_setDC(HB_A_PWM, 0);
    }
}

/**
 * @brief Sets the voltage for motor 2.
 * 
 * This function sets the voltage for motor 2 and sets the PWM duty cycle
 * 
 * @param voltage The voltage for motor 2.
 */
void hBridge_setMotor2(float voltage)
{
    HB_STB = 1;
    if(voltage > 0){
        HB_B_IN_1 = 1;
        HB_B_IN_2 = 0;
        PWM_setDC(HB_B_PWM, voltage / HB_MOTOR_VOLTAGE);
    } else if(voltage < 0){
        HB_B_IN_1 = 0;
        HB_B_IN_2 = 1;
        PWM_setDC(HB_B_PWM, -voltage / HB_MOTOR_VOLTAGE);
    } else {
        HB_B_IN_1 = 0;
        HB_B_IN_2 = 0;
        PWM_setDC(HB_B_PWM, 0);
    }
}