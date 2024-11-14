/**
 * file hardware.h
 */

#ifndef HARDWARE_H
#define HARDWARE_H

/* Oscillator defines */
#define PLL_FREQUENCY 20000000UL // Crystal frequency (currently supports 7.3728Mhz, 16MHz and 20MHz) [Hz]

/* Design Parameters*/
#define ROBOT_WHEEL_DIAMETER 62              // Diameter of the wheels [mm]
#define ROBOT_WHEEL_SPACING 95.0             // Distance between the wheels [mm]
#define ROBOT_SENSOR_CENTER_OFFSET_SIDE 36.0 // Distance from the side sensors to the center of the robot [mm]
#define ROBOT_SENSOR_AXIS_OFFSET 35.0        // Distance from the front sensors to the center of the robot [mm]

/* UART */
#define UART_BAUD_RATE 115200 // Baud rate for UART1 [bytes/s]

/* Distance Sensors */
#define SENSORS_N 3                    // Number of sensors on the micromouse
#define SENSORS_MAX 150                // Max distance reading [mm]
#define SENSORS_MAX_GOOD_READING_MM 70 // Max distance reading for a good reading [mm]

/* Sensor conversion coefficients [12bit to mm, 5th degree poly] */
#define SENSORS_POLY5_A -3.90229621e-15
#define SENSORS_POLY5_B 3.91843980e-11
#define SENSORS_POLY5_C -1.61769837e-07
#define SENSORS_POLY5_D 3.51976156e-04
#define SENSORS_POLY5_E -4.27387529e-01
#define SENSORS_POLY5_F 2.66029278e+02

/* Power */
#define BATTERY_VOLTAGE 7.4 // Battery voltage [V]

/* Motors */
#define MOTORS_MAX_VOLTAGE 6.0                       // Supply voltage for the Motors going through the H-Bridge [V]
#define MOTORS_GEAR_RATIO 33                         // Gear ratio of the motors  [gear ratio:1]
#define MOTORS_RPM_TO_VOLTAGE_CONSTANT_LEFT 0.03125  // Constant to convert RPM to voltage [V/RPM]
#define MOTORS_RPM_TO_VOLTAGE_CONSTANT_RIGHT 0.03045 // Constant to convert RPM to voltage [V/RPMs]
#define MOTORS_MAX_RPM 180                           // Max RPM of Motor [RPM]

/* Encoders */
#define ENCODER_PPR 16 // Motor Encoder pulses per revolution (not accounting for gear ratio) [pulses/rev]

#endif /* HARDWARE_H */