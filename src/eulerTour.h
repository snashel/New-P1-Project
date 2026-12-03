
#ifndef P1_EULERTOUR_H
#define P1_EULERTOUR_H

#include "functions.h"

/**
 * Creates the eulerian tour over the graph! :)
 * @param graph the graph.
 * @param eulerianTour the array of ID's. Has to be malloc'd by the caller according to the amount of nodes expected to be traversed.
 * @return the total length of the path.
 */
int euler_tour(Graph graph, unsigned short** eulerianTour);
void construct_intree(Node* startNode);

/**
 * Constructs the euler tour as an array of the ID's of the nodes it traverses.
 * @param startNode The node to start from.
 * @param eulerianTour The array of ID's.
 * @param position The position in the array each node should be placed at.
 * @return the total length of the path.
 */
int construct_euler_tour(Node* startNode, unsigned short** eulerianTour, unsigned short position);






#endif //P1_EULERTOUR_H
