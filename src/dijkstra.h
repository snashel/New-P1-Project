#ifndef P1_DIJKSTRA_H
#define P1_DIJKSTRA_H

#include "functions.h"

int dijkstra(Arc* path[]);
Arc** dijkstraEJ(Node* startNode, Node* endNode, int* shortestPathSize);

#endif //P1_DIJKSTRA_H
