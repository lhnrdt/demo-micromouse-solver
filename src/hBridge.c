#include "hBridge.h"
#include "PWM.h"


void hBridge_setup()
{
    PWM_setup();
    HB_A_IN_1 = 0;
    HB_A_IN_2 = 0;
    HB_B_IN_1 = 0;
    HB_B_IN_2 = 0;
    HB_STB = 0;
}

void hBridge_standby()
{
    HB_STB = 0;
}

void hBridge_brakeMotor1()
{
    HB_A_IN_1 = 1;
    HB_A_IN_2 = 1;
    PWM_setDC(HB_A_PWM, 0);
}

void hBridge_brakeMotor2()
{
    HB_B_IN_1 = 1;
    HB_B_IN_2 = 1;
    PWM_setDC(HB_B_PWM, 0);
}

void hBridge_setMotor1(float voltage)
{
    HB_STB = 1;
    if(voltage > 0){
        HB_A_IN_1 = 1;
        HB_A_IN_2 = 0;
        if (voltage > MOTORS_MAX_V) {
            voltage = MOTORS_MAX_V;
        }
        PWM_setDC(HB_A_PWM, voltage / HB_MOTOR_VOLTAGE);
    } else if(voltage < 0){
        HB_A_IN_1 = 0;
        HB_A_IN_2 = 1;
        if (voltage < -MOTORS_MAX_V) {
            voltage = -MOTORS_MAX_V;
        }
        PWM_setDC(HB_A_PWM, -voltage / HB_MOTOR_VOLTAGE);
    } else {
        HB_A_IN_1 = 0;
        HB_A_IN_2 = 0;
        PWM_setDC(HB_A_PWM, 0);
    }
}

void hBridge_setMotor2(float voltage)
{
    HB_STB = 1;
    if(voltage > 0){
        HB_B_IN_1 = 1;
        HB_B_IN_2 = 0;
        if (voltage > MOTORS_MAX_V) {
            voltage = MOTORS_MAX_V;
        }
        PWM_setDC(HB_B_PWM, voltage / HB_MOTOR_VOLTAGE);
    } else if(voltage < 0){
        HB_B_IN_1 = 0;
        HB_B_IN_2 = 1;
        if (voltage < -MOTORS_MAX_V) {
            voltage = -MOTORS_MAX_V;
        }
        PWM_setDC(HB_B_PWM, -voltage / HB_MOTOR_VOLTAGE);
    } else {
        HB_B_IN_1 = 0;
        HB_B_IN_2 = 0;
        PWM_setDC(HB_B_PWM, 0);
    }
}