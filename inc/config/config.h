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

#include "controlConfig.h"
#include "hardwareConfig.h"
#include "ioConfig.h"
#include "mazeConfig.h"
#include "pcbConfig.h"
#include "systemConfig.h"

/* Constants and precomputes */
#define M_PI 3.14159265358979323846                                                                          // Pi constant
#define US_TO_MIN 1.66667e-8                                                                                 // 1 / 60e6 - Conversion factor from microseconds to minutes
#define US_TO_SEC 1.0e-6                                                                                     // 1 / 1e6 - Conversion factor from microseconds to seconds
#define MS_TO_US 1000.0                                                                                      // 1e3 - Conversion factor from milliseconds to microseconds
#define ROTATION_TO_WHEEL_FACTOR (double)(ROBOT_WHEEL_SPACING / ROBOT_WHEEL_DIAMETER)                        // ROBOT_WHEEL_SPACING / ROBOT_WHEEL_DIAMETER - Conversion factor from rotation in radians to wheel rotation
#define TICKS_PER_US_TO_RPM_FACTOR 60.0e6 / (ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE)                    // Conversion factor from ticks per microsecond to RPM
#define DELTA_TICKS_TO_DELTA_DIST ROBOT_WHEEL_DIAMETER *M_PI / (ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE) // Conversion factor from delta ticks to delta meters
#define DELTA_TICKS_TO_DELTA_RAD 2 * M_PI / (ENCODER_PPR * MOTORS_GEAR_RATIO * QEI_XMODE)                    // Conversion factor from delta ticks to delta radians
#define WHEEL_ANGLE_TO_DISTANCE ROBOT_WHEEL_DIAMETER *M_PI / 360.0                                           // Conversion factor from wheel angle to distance traveled [mm]

#endif
