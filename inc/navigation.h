/*
 * File:   navigation.h
 * Author: Johannes
 *
 * Provides high-level functions for exploring the maze.
 * Uses the movement functions provided in movement.h.
 *
 *
 * Created on December 6, 2023, 1:55 PM
 */

#ifndef NAVIGATION_H
#define NAVIGATION_H

#include "state.h"
#include "world.h"

void navigation_startNavigationLoop(float rpm, int wait);

void navigation_senseWalls(Cell *currentCell, Direction direction);

#endif /* NAVIGATION_H */
