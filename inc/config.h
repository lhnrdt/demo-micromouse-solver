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

/* Interrupt Priorities*/
#define TIMER1_PRIORITY 4
#define TIMER2_PRIORITY 5
#define TIMER3_PRIORITY 6

#define TIMER_GLOBAL_PRIORITY 7

#define QEI_PRIORITY 6

#define UART1_PRIORITY 5

#define DMA_ADC_PRIORITY 5
#define DMA_UART_PRIORITY 1

#define SWITCH_PRIORITY 3

/* Pulse width modulation defines */
#define PWM_FREQUENCY 25000 // PWM frequency in [Hz]

/* Quadrature encoder defines */
#define QEI_XMODE 4                  // [counts per pulse]
#define QEI_RPM_SMOOTHING_FACTOR 0.8 // Smoothing factor for the RPM calculation
#define QEI_MAX_DELTA_T 1e6          // Max time between updates [us]

/* UART defines */
#define UART_BAUD_RATE 115200 // Baud rate for UART1 [bytes/s]
#define UART_RXBUFFER_SIZE 128    // Size of the UART1 receive buffer [bytes]

/* Serialize Character defines */
#define UART_MAZE_PIN_CHAR 'o'
#define UART_MAZE_HWALL_CHARS "---"
#define UART_MAZE_VWALL_CHAR '|'
#define UART_MAZE_NO_HWALL_CHARS "   "
#define UART_MAZE_NO_VWALL_CHAR ' '

/* Remapable pins */
#define RP_U1_RX 8   // UART1 RX pin
#define RP_QEI1_A 23 // QEI1 A input pin
#define RP_QEI1_B 22 // QEI1 B input pin
#define RP_QEI2_A 25 // QEI2 A input pin
#define RP_QEI2_B 24 // QEI2 B input pin

/* Sensor defines */
#define SENSORS_N 5                                // Number of sensors on the micromouse
#define SENSORS_ENCODER_PPR 16                     // Motor Encoder pulses per revolution (not accounting for gear ratio) [pulses/rev]
#define SENSORS_FILTER_WINDOW_SIZE 5               // Window size for the moving average filter
#define SENSORS_ACTIVATE_ORTHOGONAL LATAbits.LATA8 // Orthogonal sensor activation pin
#define SENSORS_ACTIVATE_DIAGONAL LATBbits.LATB4   // Diag sensor activation pin
#define SENSORON 1                                 // Sensor is on when the pin is high
#define SENSOROFF 0                                // Sensor is off when the pin is low
#define SENSORS_MAX_GOOD_READING_MM 150            // Max distance reading for a good reading [mm]

/* Sensor conversion coefficients [12bit to mm, 5th degree poly] */
#define SENSORS_POLY5_A -3.90229621e-15
#define SENSORS_POLY5_B 3.91843980e-11
#define SENSORS_POLY5_C -1.61769837e-07
#define SENSORS_POLY5_D 3.51976156e-04
#define SENSORS_POLY5_E -4.27387529e-01
#define SENSORS_POLY5_F 2.66029278e+02

/* H-Bridge defines */
#define HB_MOTOR_VOLTAGE 9.0      // Supply voltage for the Motors going through the H-Bridge [V]
#define HB_A_IN_1 LATAbits.LATA10 // H-Bridge output pin1 Channel A
#define HB_A_IN_2 LATAbits.LATA7  // H-Bridge output pin2 Channel A
#define HB_B_IN_1 LATBbits.LATB12 // H-Bridge output pin1 Channel B
#define HB_B_IN_2 LATBbits.LATB11 // H-Bridge output pin2 Channel B
#define HB_A_PWM 1                // H-Bridge PWM output (PWM1H1)
#define HB_B_PWM 3                // H-Bridge PWM output (PWM1H3)
#define HB_STB LATBbits.LATB13    // H-Bridge Standby pin

/* LED defines */
#define IO_LED_FRONT LATAbits.LATA4 // Front LED pin
#define IO_LED_BACK LATBbits.LATB9  // Back LED pin
#define IO_LED_AMBER LATAbits.LATA9      // LED1 pin
#define IO_LED_GREEN LATCbits.LATC3      // LED2 pin
#define IO_LED_YELLOW LATCbits.LATC4      // LED3 pin
#define IO_LED_RED LATCbits.LATC5      // LED4 pin
#define LEDON 1                     // LED is on when the pin is low
#define LEDOFF 0                    // LED is off when the pin is high

/* Bluetooth defines */
#define IO_BT_ST_1 PORTBbits.RB5 // Bluetooth status pin 1
#define IO_BT_ST_2 PORTBbits.RB6 // Bluetooth status pin 2

/* Switch defines */
#define IO_SW1 !PORTAbits.RA1 // SW1 pin

/*General PID Defines*/
#define PID_INTEGRAL_MAX_FACTOR 0.5
#define PID_MAX_DELTA_T 100e3 // Max time between updates [us]

/*Movement PID Defines*/
#define MOVEMENT_FORWARD_MAX_RPM_FACTOR 0.85
#define MOVEMENT_RPM_ZERO_TOLERANCE 5.0
#define MOVEMENT_ROTATION_TOLERANCE 3.0
#define MOVEMENT_TURN_OFFSET 10.0

#define MOVEMENT_PID_ANGLE_ID 2
#define MOVEMENT_PID_ANGLE_KP 2
#define MOVEMENT_PID_ANGLE_KI 0.0
#define MOVEMENT_PID_ANGLE_KD 0.0
#define MOVEMENT_PID_ANGLE_SMOOTHING .8
#define MOVEMENT_PID_ANGLE_MAX_ACC -1
#define MOVEMENT_PID_ANGLE_MAX_OUTPUT (MOTORS_MAX_RPM * 0.5)

#define MOVEMENT_PID_OFFSET_ID 3
#define MOVEMENT_PID_OFFSET_KP 2
#define MOVEMENT_PID_OFFSET_KI 0.0
#define MOVEMENT_PID_OFFSET_KD 0.0
#define MOVEMENT_PID_OFFSET_SMOOTHING .8
#define MOVEMENT_PID_OFFSET_MAX_ACC -1
#define MOVEMENT_PID_OFFSET_MAX_OUTPUT (MOTORS_MAX_RPM * 0.6)

#define MOVEMENT_PID_ROTATION_LEFT_ID 4
#define MOVEMENT_PID_ROTATION_RIGHT_ID 5
#define MOVEMENT_PID_ROTATION_KP 2.0
#define MOVEMENT_PID_ROTATION_KI 0.0
#define MOVEMENT_PID_ROTATION_KD 0.0
#define MOVEMENT_PID_ROTATION_SMOOTHING 0.0
#define MOVEMENT_PID_ROTATION_MAX_ACC -1
#define MOVEMENT_PID_ROTATION_MAX_OUTPUT (MOTORS_MAX_RPM * 0.3)

#define MOVEMENT_PID_DISTANCE_ID 6
#define MOVEMENT_PID_DISTANCE_KP 2
#define MOVEMENT_PID_DISTANCE_KI 0
#define MOVEMENT_PID_DISTANCE_KD 0
#define MOVEMENT_PID_DISTANCE_SMOOTHING 0.0
#define MOVEMENT_PID_DISTANCE_MAX_ACC -1

/* Motors config */
#define MOTORS_GEAR_RATIO 33                         // Gear ratio of the motors  [gear ratio:1]
#define MOTORS_BITS_OF_RESOLUTION 10                 // Bits of resolution of the encoder [nbits]
#define MOTORS_RPM_TO_VOLTAGE_CONSTANT_LEFT 0.03125  // Constant to convert RPM to voltage [V/RPM]
#define MOTORS_RPM_TO_VOLTAGE_CONSTANT_RIGHT 0.03045 // Constant to convert RPM to voltage [V/RPM]
#define MOTORS_MAX_V 6.0                             // Max voltage of Motor [V]
#define MOTORS_MAX_RPM 180                           // Max RPM of Motor [RPM]

/* Motors PID Defines*/
#define MOTORS_PID_LEFT_ID 0
#define MOTORS_PID_RIGHT_ID 1
#define MOTORS_PID_KP 0.012      // 0.025          // PID controller Gain constant
#define MOTORS_PID_KI 1.2        // 1.2           // PID controller Integral constant
#define MOTORS_PID_KD 0.0023     // 0.0023        // PID controller Derivative constant
#define MOTORS_PID_SMOOTHING 0.8 // Smoothing factor for the derivative error
#define MOTORS_PID_MAX_ACC 200   // Max acceleration of the motors [RPM/s]

/* Design Parameters*/
#define ROBOT_SENSOR_CENTER_OFFSET_SIDE 45.0    // Distance from the side sensors to the center of the robot [mm]
#define ROBOT_SENSOR_CENTER_OFFSET_DIAG 35.0    // Distance from the diagonal sensors to the center of the robot [mm]
#define ROBOT_SENSOR_TRIANGLE_OFFSET_SIDE 34.5  // Distane from the side sensors to the intersection of the diagonal sensors [mm]
#define ROBOT_SENSOR_TRIANGLE_OFFSET_DIAG 35.95 // Distane from the diagonal sensors to the intersection of the side sensors [mm]
#define ROBOT_SENSOR_TRIANGLE_ANGLE 0.7853981   // (45 * PI/180) - Angle between the side sensors and the diagonal sensors [rad]
#define ROBOT_WHEEL_DIAMETER 60.0               // Diameter of the wheels [mm]
#define ROBOT_WHEEL_SPACING 94.0                // Distance between the wheels [mm]
#define ROBOT_SENSOR_AXIS_OFFSET 35.0           // Length of the robot [mm]
#define BRAKING_DISTANCE 5.0                   // Distance to stop the robot [mm]

/*  Simulation defines */
#define SIM_SIMULATION_MODE 0        // Simulation mode enabled
#define SIM_SIMULATION_ACTUATOR_ID 0 // The actuator ID for the simulation controller
#define SIM_MOTORLEFT_ACTUATOR_ID 1  // The actuator ID for the left motor
#define SIM_MOTORRIGHT_ACTUATOR_ID 2 // The actuator ID for the right motor
#define SIM_SENSOR_ACTUATOR_ID 3     // The actuator ID for the sensor controller
#define ENABLE_ALL_SENSORS 0x02      // Enable all sensors message [byte]
#define DISABLE_ALL_SENSORS 0x03     // Disable all sensors message [byte]
#define ENABLE_TX 0x01               // Enable transmission of sensor data message [byte]
#define DISABLE_TX 0x00              // Disable transmission of sensor data message [byte]
#define REQUEST_RESET 0xab           // Reset message byte

/* Maze Defines */
#define MAZE_SIZE 6              // Number of rows and columns in the maze
#define MAZE_CELL_SIZE 180.0     // Size of the cells [mm]
#define MAZE_WALL_THICKNESS 12.0 // Thickness of the walls [mm]
#define MAZE_GOAL_X 2            // X coordinate of the goal cell
#define MAZE_GOAL_Y 2            // Y coordinate of the goal cell

/* Constants*/
#define ENCODER_RESOLUTION (SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE)
#define M_PI 3.14159265358979323846                                                                                  // Pi constant
#define US_TO_MIN 1.66667e-8                                                                                         // 1 / 60e6 - Conversion factor from microseconds to minutes
#define US_TO_SEC 1.0e-6                                                                                             // 1 / 1e6 - Conversion factor from microseconds to seconds
#define MS_TO_US 1000.0                                                                                              // 1e3 - Conversion factor from milliseconds to microseconds
#define SPEED_TO_RPM_FACTOR 318.3098862                                                                              // 60.0 * 1000.0 / (M_PI * ROBOT_WHEEL_DIAMETER) - Conversion factor from speed in meter per second to RPM
#define ROTATION_TO_WHEEL_FACTOR 1.60                                                                                // ROBOT_WHEEL_SPACING / ROBOT_WHEEL_DIAMETER - Conversion factor from rotation in radians to wheel rotation
#define DEG_PER_US_TO_RPM_FACTOR 1e6 * 60 / 360                                                                      // Conversion factor from degrees per microsecond to RPM
#define TICKS_PER_US_TO_RPM_FACTOR 60.0e6 / (SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE)                    // Conversion factor from ticks per microsecond to RPM
#define DELTA_TICKS_TO_DELTA_DIST ROBOT_WHEEL_DIAMETER *M_PI / (SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE) // Conversion factor from delta ticks to delta meters
#define DELTA_TICKS_TO_DELTA_RAD 2 * M_PI / (SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE)                    // Conversion factor from delta ticks to delta radians
#define COUNT_PER_US_TO_RPM_FACTOR (1e6 * 60 / (SENSORS_ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE))
#define WHEEL_ANGLE_TO_DISTANCE ROBOT_WHEEL_DIAMETER *M_PI / 360.0 // Conversion factor from wheel angle to distance traveled [mm]

#endif
