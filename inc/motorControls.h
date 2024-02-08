/*
 * File:   motorControls.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:54 PM
 */

#ifndef MOTORCONTROLS_H
#define MOTORCONTROLS_H
#include <xc.h>
#include <stdint.h>

void setMotorVoltage(uint8_t actuatorId, float voltage);

#endif /* MOTORCONTROLS_H */
