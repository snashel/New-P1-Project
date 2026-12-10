#ifndef P1_EDMONDJOHNSON_H
#define P1_EDMONDJOHNSON_H

#include "functions.h"

void edmonds_johnson(Graph stronglyConnectedDigraph);
void circulation_problem(Graph stronglyConnectedDigraph, Node** positiveDegreeNodes, Node** negativeDegreeNodes, int oddInDegreeNodeAmount, int oddOutDegreeNodeAmount);


#endif //P1_EDMONDJOHNSON_H
