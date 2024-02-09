/*
 * File:   maze.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:58 PM
 */

#ifndef MAP_H
#define MAP_H
#include "exploration.h"

typedef struct
{
    // nodes: exploration_MazeNode[];
} maze_MazeGraph;

/**
 * Builds the maze of the labyrinth based on the exploration data
 * @param explorationData[] -> Data collected during the exlploration
 * TODO: Implement
 */
void maze_buildMaze(float explorationData[]);

/**
 * Find the fastes way from start tho the goal through the labyrinth
 * @param maze[][] -> Maze of the labyrinth
 * @param start
 * @param goal
 * TODO: Implement
 */
void maze_findPath(float maze[], int start, int goal);

/**
 * Adds a node to the maze
 *
 * TODO: Implement
 */
exploration_MazeNode maze_addNode(exploration_MazeNode node, exploration_MazeNode previousNode);

/**
 * Returns the node at the given position
 * @param x
 * @param y
 * @return exploration_MazeNode or NULL if no node exists at the given position
 * TODO: Implement
 */
exploration_MazeNode maze_getNodeFromPosition(int x, int y);

/**
 * Visualizes the maze
 * [1, 0, 3], [1, 1, 2]
 * 
 * TODO: Implement
 */
void maze_serializeMaze();

/**
 * Loads the maze from a string
 * TODO: Implement
 */
void maze_loadMaze(char maze[]);

#endif /* MAP_H */
