#ifndef P1_EDMONDJOHNSON_H
#define P1_EDMONDJOHNSON_H

#include <functions.h>

void edmondJohnson(Graph stronglyConnectedDigraph);
bool isEvenDegree(Graph digraph, Node** negativeDegreeNodes, Node** positiveDegreeNodes, int* oddOutDegreeNodeAmount, int* oddInDegreeNodeAmount);
void setFlowToOne(Graph digraph);
void circulation_problem(Graph stronglyConnectedDigraph);
int eulerianTourLength(Graph digraph);


#endif //P1_EDMONDJOHNSON_H
