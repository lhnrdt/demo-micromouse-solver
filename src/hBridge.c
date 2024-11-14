#include "hBridge.h"
#include "PWM.h"

float hBridge_motor1Voltage = 0.0;
float hBridge_motor2Voltage = 0.0;

void hBridge_setup()
{
    PWM_setup();
}

void hBridge_brakeMotor1()
{
    PWM_setDC(&HB_A_PWM, 0);
    P1OVDCONbits.POVD1H = 1;
    P1OVDCONbits.POVD1L = 1;
}

void hBridge_brakeMotor2()
{
    PWM_setDC(&HB_B_PWM, 0);
    P1OVDCONbits.POVD2H = 1;
    P1OVDCONbits.POVD2L = 1;
}

float clampVoltage(float voltage)
{
    if (voltage > MOTORS_MAX_VOLTAGE)
    {
        return MOTORS_MAX_VOLTAGE;
    }
    else if (voltage < -MOTORS_MAX_VOLTAGE)
    {
        return -MOTORS_MAX_VOLTAGE;
    }
    return voltage;
}

void hBridge_setMotor1(float voltage)
{

    float powerInPercent = clampVoltage(voltage) / BATTERY_VOLTAGE; // scale power to battery voltage

    P1OVDCONbits.POVD1H = 0; // Disable override for PWM2H
    P1OVDCONbits.POVD1L = 0; // Disable override for PWM2L

    // forward
    if (powerInPercent < 0)
    {
        // slow decay: drive one side high and apply PWM to the other
        P1OVDCONbits.POVD1H = 1; // Enable override for PWM2H
        P1OVDCONbits.POUT1H = 0; // Set PWM2H low (non-PWM side)
        powerInPercent *= -1;
    }
    else if (powerInPercent > 0)
    {
        // slow decay: reverse of forward direction
        P1OVDCONbits.POVD1L = 1; // Enable override for PWM2L
        P1OVDCONbits.POUT1L = 0; // Set PWM2L low (non-PWM side)
    }
    PWM_setDC(&HB_A_PWM, powerInPercent);
}

void hBridge_setMotor2(float voltage)
{
    float powerInPercent = clampVoltage(voltage) / BATTERY_VOLTAGE; // scale power to battery voltage

    P1OVDCONbits.POVD2H = 0; // Disable override for PWM2H
    P1OVDCONbits.POVD2L = 0; // Disable override for PWM2L

    // forward
    if (powerInPercent < 0)
    {
        // slow decay: reverse of forward direction
        P1OVDCONbits.POVD2L = 1; // Enable override for PWM2L
        P1OVDCONbits.POUT2L = 0; // Set PWM2L low (non-PWM side)
        powerInPercent *= -1;
    }
    else if (powerInPercent > 0)
    {
        // slow decay: drive one side high and apply PWM to the other
        P1OVDCONbits.POVD2H = 1; // Enable override for PWM2H
        P1OVDCONbits.POUT2H = 0; // Set PWM2H low (non-PWM side)
    }
    PWM_setDC(&HB_B_PWM, powerInPercent);
}