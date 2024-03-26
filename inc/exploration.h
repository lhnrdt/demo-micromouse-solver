/*
 * File:   exploration.h
 * Author: Johannes
 *
 * Provides high-level functions for exploring the maze.
 * Uses the movement functions provided in movement.h.
 *
 *
 * Created on December 6, 2023, 1:55 PM
 */

#ifndef EXPLORATION_H
#define EXPLORATION_H

#include "world.h"
#include "state.h"

void exploration_exploreMaze(float rpm, int wait);

void exploration_senseWalls(Cell *currentCell, Direction direction);

#endif /* EXPLORATION_H */
