#ifndef P1_EDMONDJOHNSON_H
#define P1_EDMONDJOHNSON_H

#include "functions.h"
#include "dijkstra.h"

void edmondJohnson(Graph stronglyConnectedDigraph);
bool isEvenDegree(Graph digraph, Node** positiveDegreeNodes, Node** negativeDegreeNodes, int* oddInDegreeNodeAmount, int* oddOutDegreeNodeAmount);
void setFlowToOne(Graph digraph);
void circulation_problem(Node** positiveDegreeNodes, Node** negativeDegreeNodes, int oddInDegreeNodeAmount, int oddOutDegreeNodeAmount);
int eulerianTourLength(Graph digraph);


#endif //P1_EDMONDJOHNSON_H
