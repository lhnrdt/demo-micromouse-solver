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
#define PLL_FREQUENCY 20000000UL // Crystal frequency (currently supports 7.3728Mhz, 16MHz and 20MHz) [Hz]

/* Pulse width modulation defines */
#define PWM_FREQUENCY 1000 // PWM frequency in [Hz]

/* Quadratre encoder defines */
#define QEI_XMODE 4 // [counts per pulse]

/* UART defines */
#define UART_BAUD_RATE 57600 // Baud rate for UART1 [bytes/s]

/* Remappable pins */
#define RP_U1_RX 9              // UART1 RX pin
#define RP_U1_TX RPOR3bits.RP7R // UART1 TX pin
#define RP_QEI_A 3              // QEI1 A input pin
#define RP_QEI_B 2              // QEI1 B input pin

/* Distance Sensor defines */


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
#define IO_LED_FRONT LATAbits.LATA4 // Front LED pin
#define IO_LED_BACK LATBbits.LATB9  // Back LED pin
#define IO_LED1 LATAbits.LATA9      // LED1 pin
#define IO_LED2 LATCbits.LATC3      // LED2 pin
#define IO_LED3 LATCbits.LATC4      // LED3 pin
#define IO_LED4 LATCbits.LATC5      // LED4 pin
#define LEDON 1                     // LED is on when the pin is low
#define LEDOFF 0                    // LED is off when the pin is high

/* Bluetooth defines */
#define IO_BT_ST_1 PORTBbits.RB5 // Bluetooth status pin 1
#define IO_BT_ST_2 PORTBbits.RB6 // Bluetooth status pin 2

/* Switch defines */
#define IO_SW1 !PORTAbits.RA1 // SW1 pin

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
