#include "hBridge.h"
#include "PWM.h"

void hbridge_setup(){
    PWM_setup();
    HB_A_IN_1 = 0;
    HB_A_IN_2 = 0;
    HB_B_IN_1 = 0;
    HB_B_IN_2 = 0;
    HB_STB = 0;
}

void hbridge_standby(){
    HB_STB = 0;
}

void hbridge_setMotor1(float voltage){
    HB_STB = 1;
    if(voltage > 0){
        HB_A_IN_1 = 1;
        HB_A_IN_2 = 0;
        PWM_setDC(HP_A_PWM, voltage / HBRIDGE_VOLTAGE);
    } else if(voltage < 0){
        HB_A_IN_1 = 0;
        HB_A_IN_2 = 1;
        PWM_setDC(HP_A_PWM, -voltage / HBRIDGE_VOLTAGE);
    } else {
        HB_A_IN_1 = 0;
        HB_A_IN_2 = 0;
        PWM_setDC(HP_A_PWM, 0);
    }
}

void hbridge_setMotor2(float voltage){
    HB_STB = 1;
    if(voltage > 0){
        HB_B_IN_1 = 1;
        HB_B_IN_2 = 0;
        PWM_setDC(HP_B_PWM, voltage / HBRIDGE_VOLTAGE);
    } else if(voltage < 0){
        HB_B_IN_1 = 0;
        HB_B_IN_2 = 1;
        PWM_setDC(HP_B_PWM, -voltage / HBRIDGE_VOLTAGE);
    } else {
        HB_B_IN_1 = 0;
        HB_B_IN_2 = 0;
        PWM_setDC(HP_B_PWM, 0);
    }
}