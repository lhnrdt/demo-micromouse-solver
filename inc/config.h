/**
 * file config.h
 *
 * This file contains all defines required to run the application. All defined values should be
 * defined here and not in the source files. This file is included in all source files.
 *
 * It is structured by topic
 *
 */
#ifndef CONFIG_H
#define CONFIG_H

#include <xc.h>

/* Oscillator defines */
#define PLL_FREQUENCY 7372800UL // Crystal frequency (currently supports 7.3728Mhz, 16MHz and 20MHz) [Hz]

/* Pulse width modulation defines */
#define PWM_FREQUENCY 1000 // PWM frequency in [Hz]

/* Quadratre encoder defines */
#define QEI_XMODE 4 // [counts per pulse]

/* UART defines */
#define UART_BAUD_RATE 57600 // Baud rate for UART1 [bytes/s]

/* Sensor defines */
#define SENSORS_N 7            // Number of sensors on the micromouse
#define SENSORS_ENCODER_PPR 16 // Motor Encoder pulses per revolution (not accounting for gear ratio) [pulses/rev]
#define SENSORS_FILTER_WINDOW_SIZE 5  // Window size for the moving average filter

/* H-Bridge defines */
#define HB_MOTOR_VOLTAGE 9        // Supply voltage for the Motors going through the H-Bridge [V]
#define HB_A_IN_1 LATAbits.LATA4  // H-Bridge output pin1 Channel A (TODO: LATAbits.LATA10 only exist for x804 family)
#define HB_A_IN_2 LATAbits.LATA3  // H-Bridge output pin2 Channel A (TODO: LATAbits.LATA7 only exist for x804 family)
#define HB_B_IN_1 LATBbits.LATB12 // H-Bridge output pin1 Channel B
#define HB_B_IN_2 LATBbits.LATB11 // H-Bridge output pin2 Channel B
#define HB_A_PWM 1                // H-Bridge PWM output (PWM1H1)
#define HB_B_PWM 3                // H-Bridge PWM output (PWM1H3)
#define HB_STB LATBbits.LATB13    // H-Bridge Standby pin

/* LED defines */
#define IO_LED4 LATBbits.LATB15 // LED4 pin
#define IO_LED5 LATBbits.LATB14 // LED5 pin
#define IO_LED6 LATBbits.LATB13 // LED6 pin
#define IO_LED7 LATBbits.LATB12 // LED7 pin
#define LEDON 0                 // LED is on when the pin is low
#define LEDOFF 1                // LED is off when the pin is high

/* Switch defines */
#define IO_SW1 !PORTBbits.RB5 // SW1 pin

/* Motors config */
#define MOTORS_GEAR_RATIO 33         // Gear ratio of the motors  [gear ratio:1]
#define MOTORS_BITS_OF_RESOLUTION 10 // Bits of resolution of the encoder [nbits]
#define MOTORS_MAX_V 6               // Max voltage of Motor [V]
#define MOTORS_MAX_RPM 1             // Max RPM of Motor [RPM]
#define MOTORS_PID_KP 0.5            // PID controller Gain constant
#define MOTORS_PID_KI 0.0            // PID controller Integral constant
#define MOTORS_PID_KD 0.0            // PID controller Derivative constant

/* Design Parameters*/
#define ROBOT_SENSOR_CENTER_OFFSET_SIDE = 45 // Distance from the side sensors to the center of the robot [mm]
#define ROBOT_SENSOR_TRIANGLE_OFFSET_SIDE = 34.5 // Distane from the side sensors to the intersection of the diagonal sensors [mm]
#define ROBOT_SENSOR_TRIANGLE_OFFSET_DIAG = 35.95 // Distane from the diagonal sensors to the intersection of the side sensors [mm]
#define ROBOT_SENSOR_TRIANGLE_ANGLE = 45 * M_PI / 180 // Angle between the side sensors and the diagonal sensors [rad]
#define ROBOT_WHEEL_DIAMETER = 35 // Diameter of the wheels [mm]
#define ROBOT_WHEEL_SPACING = 94 // Distance between the wheels [mm]

/*  Simulation defines */
#define SIM_SIMULATION_MODE 1        // Simulation mode enabled
#define SIM_SIMULATION_ACTUATOR_ID 0 // The actuator ID for the simulation controller
#define SIM_MOTORLEFT_ACTUATOR_ID 1  // The actuator ID for the left motor
#define SIM_MOTORRIGHT_ACTUATOR_ID 2 // The actuator ID for the right motor
#define SIM_SENSOR_ACTUATOR_ID 3     // The actuator ID for the sensor controller
#define ENABLE_ALL_SENSORS 0x02      // Enable all sensors message [byte]
#define DISABLE_ALL_SENSORS 0x03     // Disable all sensors message [byte]
#define ENABLE_TX 0x01               // Enable transmission of sensor data message [byte]
#define DISABLE_TX 0x00              // Disable transmission of sensor data message [byte]
#define REQUEST_RESET 0xab           // Reset message byte

#endif
