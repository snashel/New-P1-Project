#ifndef P1_EDMONDJOHNSON_H
#define P1_EDMONDJOHNSON_H

#include "functions.h"
#include "dijkstra.h"

void edmondJohnson(Graph stronglyConnectedDigraph);
bool isEvenDegree(Graph digraph, Node** negativeDegreeNodes, Node** positiveDegreeNodes, int* oddOutDegreeNodeAmount, int* oddInDegreeNodeAmount);
void setFlowToOne(Graph digraph);
void circulation_problem(Graph stronglyConnectedDigraph, Node** positiveDegreeNodes, Node** negativeDegreeNodes, int oddOutDegreeNodeAmount, int oddInDegreeNodeAmount);
int eulerianTourLength(Graph digraph);


#endif //P1_EDMONDJOHNSON_H
