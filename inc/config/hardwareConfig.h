/**
 * file hardware.h
 */

#ifndef HARDWARE_H
#define HARDWARE_H

/* Design Parameters*/
/*
 *             C
 *          ┝━━━━━┫
 *
 *    O═════O═════O        ┰
 *    │           │        │
 *    │           │    _   │ D
 *  ║ │           │ ║  │   │
 *  ╟─│           │─╢  │ A ┴
 *  ║ │           │ ║  │
 *    │           │    ‾
 *    │           │
 *    ╘═══════════╛
 *
 *  ┝━━━━━━━━━━━━━━━┫
 *          B
 */

#define ROBOT_WHEEL_DIAMETER 60              // A: Diameter of the wheels [mm]
#define ROBOT_WHEEL_SPACING 92.0             // B: Distance between the wheels [mm]
#define ROBOT_SENSOR_CENTER_OFFSET_SIDE 36.0 // C: Distance from the side sensors to the center of the robot [mm]
#define ROBOT_SENSOR_AXIS_OFFSET 45.0        // D: Distance from the front sensors to the center of the robot [mm]

/* Distance Sensors */
#define SENSORS_N 3                    // Number of sensors on the micromouse (Warning: If this is changed you need to adjust sensors.h accordingly!)
#define SENSORS_MAX 150                // Max distance reading [mm]
#define SENSORS_MAX_GOOD_READING_MM 120 // Max distance reading for a good reading [mm]
#define SENSORS_WALL_THRESHOLD 65      // If measurement is smaller, a wall is detected [mm]
// Sensor curve: {ADC value (12bit), distance in mm}
#define SENSORS_CURVE                                                                                                                       \
    {                                                                                                                                       \
        {2450, 20}, {2000, 27}, {1489, 40}, {1060, 60}, {813, 80}, {643, 100}, {513, 120}, {409, 140}, {321, 160}, {245, 180}, { 178, 200 } \
    }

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