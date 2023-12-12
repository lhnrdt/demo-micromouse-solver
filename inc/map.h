/* 
 * File:   map.h
 * Author: proto
 *
 * Created on December 6, 2023, 1:58 PM
 */

#ifndef MAP_H
#define	MAP_H


#endif	/* MAP_H */

/**
 * Builds the map of the labyrinth based on the exploration data
 * @param explorationData[] -> Data collected during the exlploration
 * TODO: Talk about the exact format of the data and the map
 */
void buildMap(float explorationData[]);


/**
 * Find the fastes way from start tho the goal through the labyrinth
 * @param map[][] -> Map of the labyrinth
 * @param start 
 * @param goal
 */
void findPath(float map[][], int start, int goal);

/**
 * Visualizes the map
 * @param map[][] -> Map of the labyrinth
 */
void drawMap(float map[][]);




