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
#define	EXPLORATION_H

#include "movement.h"
#include "map.h"
#include "sensors.h"

/* To be implemented in map.h */
typedef struct {
    // Pointers to adjacent nodes
    // degree
    // position
    // type (start, goal)
} MazeNode;

/* To be implemented in sensors.h */
typedef struct {
    //
} MouseState;



/**
 * Explores the maze, mapping it as it goes. Returns the completed maze.
 * Uses Depth-First Search to explore the maze. This guarantees that the maze
 * will be explored completely.
 * 
 * Strategy:
 * Convert the current state of the mouse into a node.
 * Add the node to the maze.
 * Move to the next possible cell.
 * If no possible cells, backtrack to the last node that has unexplored nodes.
 * If no unexplored nodes, the maze is complete.
 * Sends progress periodically to the PC.
 * 
 * NOTE: If we can assume no closed sections, completeness can be checked by
 * checking the number of nodes in the maze. If it is equal to the number of
 * cells in the maze, the maze is complete.
 * 
 * @return The root node of the explored maze.
 * 
*/
MazeNode exploreMaze(const MouseState *initialState);

/**
 * Converts the current state of the mouse into a node.
 * The node should contain pointers to the nodes that are adjacent to it.
 * QUESTION: Move this to sensors.h?
 * 
 * @return The node that the mouse is currently in.
*/
static MazeNode convertStateToNode(const MouseState *mouseState);

/**
 * Moves the mouse to the next cell. This can be a straight, intersection, turn or dead end.
 * 
 * QUESTION: How to detect next cell on a straight? distance?
 * 
 * @return The node that the mouse moved to.
 * 
*/
MazeNode moveToNextCell(const MouseState *mouseState);

/**
 * Backtracks to the last node with min degree of 3 (no need to check straight) 
 * that has unexplored nodes adjacent to it.
 * 
 * @return The node that was backtracked to.
 * 
*/
MazeNode backtrack(MazeNode *currentNode, const MouseState *mouseState);

#endif	/* EXPLORATION_H */

