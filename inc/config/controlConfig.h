/**
 * @file control.h
 */

#ifndef CONTROL_H
#define CONTROL_H

#include "hardwareConfig.h"
#include "mazeConfig.h"

#define SAFE_STOP_SPEED 10.0 // Speed at which it is safe to perform a stop without skidding [RPM]

/*General PID Defines*/
#define PID_INTEGRAL_MAX_FACTOR 0.5 // Max integral factor [0-1]
#define PID_MAX_DELTA_T 50e3        // Max time between updates [us]

/*Movement PID Defines*/
#define MOVEMENT_FORWARD_MAX_RPM_FACTOR 0.85                                      // percentage of max RPM available to move forwards [0-1]
#define MOVEMENT_ROTATION_TOLERANCE 3.0                                           // Allowed angle offset for a turn to be considered complete [deg]
#define BRAKING_DISTANCE 120                                                      // Minimum distance before slowing down  [mm]
#define STOP_BEFORE_WALL_DISTANCE (MAZE_CELL_SIZE / 2) - ROBOT_SENSOR_AXIS_OFFSET // Minimum distance before stopping infront of a wall [mm]
#define WALL_SENSE_OFFSET_MM MAZE_CELL_SIZE / 2                                   // distance after e24ntering a new cell to sensing if there is a wall [mm]
#define DISTANCE_AFTER_SPACING_MM 110.0                                           // distance after entering a new cell to stop [mm]
#define MIN_GAP_WIDTH 90                                                          // minimum distance without wall to be considered a gap [mm]

#define MOVEMENT_PID_ANGLE_ID 2                              // PID controller ID for the angle
#define MOVEMENT_PID_ANGLE_KP 2                              // angle controller proportional gain
#define MOVEMENT_PID_ANGLE_KI 0.0                            // angle controller integral gain
#define MOVEMENT_PID_ANGLE_KD 0.0                            // angle controller derivative gain
#define MOVEMENT_PID_ANGLE_SMOOTHING .8                      // angle controller derivative smoothing factor
#define MOVEMENT_PID_ANGLE_MAX_ACC -1                        // angle controller maximum acceleration [RPM/s]
#define MOVEMENT_PID_ANGLE_MAX_OUTPUT (MOTORS_MAX_RPM * 0.5) // angle controller maximum output [RPM]

#define MOVEMENT_PID_OFFSET_ID 3                              // PID controller ID for the offset
#define MOVEMENT_PID_OFFSET_KP 2                              // offset controller proportional gain
#define MOVEMENT_PID_OFFSET_KI 0.0                            // offset controller integral gain
#define MOVEMENT_PID_OFFSET_KD 0.0                            // offset controller derivative gain
#define MOVEMENT_PID_OFFSET_SMOOTHING .8                      // offset controller derivative smoothing factor
#define MOVEMENT_PID_OFFSET_MAX_ACC -1                        // offset controller maximum acceleration [RPM/s]
#define MOVEMENT_PID_OFFSET_MAX_OUTPUT (MOTORS_MAX_RPM * 0.6) // offset controller maximum output [RPM]

#define MOVEMENT_PID_ROTATION_LEFT_ID 4                         // PID controller ID for the left rotation
#define MOVEMENT_PID_ROTATION_RIGHT_ID 5                        // PID controller ID for the right rotation
#define MOVEMENT_PID_ROTATION_KP 2.0                            // rotation controller proportional gain
#define MOVEMENT_PID_ROTATION_KI 0                              // rotation controller integral gain
#define MOVEMENT_PID_ROTATION_KD 0.0025                         // rotation controller derivative gain
#define MOVEMENT_PID_ROTATION_SMOOTHING 0.0                     // rotation controller derivative smoothing factor
#define MOVEMENT_PID_ROTATION_MAX_ACC -1                        // rotation controller maximum acceleration [RPM/s]
#define MOVEMENT_PID_ROTATION_MAX_OUTPUT (MOTORS_MAX_RPM * 0.3) // rotation controller maximum output [RPM]

#define MOVEMENT_PID_DISTANCE_ID 6          // PID controller ID for the distance
#define MOVEMENT_PID_DISTANCE_KP 2          // distance controller proportional gain
#define MOVEMENT_PID_DISTANCE_KI 0          // distance controller integral gain
#define MOVEMENT_PID_DISTANCE_KD 0          // distance controller derivative gain
#define MOVEMENT_PID_DISTANCE_SMOOTHING 0.0 // distance controller derivative smoothing factor
#define MOVEMENT_PID_DISTANCE_MAX_ACC -1    // distance controller maximum acceleration [RPM/s]

/* Motors PID Defines*/
#define MOTORS_PID_LEFT_ID 0     // PID controller ID for the left motor
#define MOTORS_PID_RIGHT_ID 1    // PID controller ID for the right motor
#define MOTORS_PID_KP 0.012      // 0.025          // PID controller Gain constant
#define MOTORS_PID_KI 1.2        // 1.2           // PID controller Integral constant
#define MOTORS_PID_KD 0.0023     // 0.0023        // PID controller Derivative constant
#define MOTORS_PID_SMOOTHING 0.8 // Smoothing factor for the derivative error
#define MOTORS_PID_MAX_ACC 350   // Max acceleration of the motors [RPM/s]
#define MOTORS_MAX_DCC 350       // Max deceleration of the motors [RPM/s]

#endif /* CONTROL_H */