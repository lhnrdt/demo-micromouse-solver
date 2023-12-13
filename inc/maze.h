/*
 * File:   maze.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:58 PM
 */

#ifndef MAP_H
#define MAP_H

typedef struct
{
    // nodes: MazeNode[];
} MazeGraph;

typedef struct
{
    // Pointers to adjacent nodes
    // degree
    // position
    // type (start, goal)
} MazeNode;

/**
 * Builds the maze of the labyrinth based on the exploration data
 * @param explorationData[] -> Data collected during the exlploration
 * TODO: Talk about the exact format of the data and the maze
 */
void buildMaze(float explorationData[]);

/**
 * Find the fastes way from start tho the goal through the labyrinth
 * @param maze[][] -> Maze of the labyrinth
 * @param start
 * @param goal
 */
void findPath(float maze[][], int start, int goal);

/**
 * Adds a node to the maze
 *
 */
MazeNode addNode(MazeNode node, MazeNode previousNode);

/**
 * Returns the node at the given position
 * @param x
 * @param y
 * @return MazeNode or NULL if no node exists at the given position
 */
MazeNode getNodeFromPosition(int x, int y);

/**
 * Visualizes the maze
 * [1, 0, 3], [1, 1, 2]
 */
void serializeMaze();

/**
 * Loads the maze from a string
*/
void loadMaze(char maze[]);

#endif /* MAP_H */
