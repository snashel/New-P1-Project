#ifndef P1_EDMONDJOHNSON_H
#define P1_EDMONDJOHNSON_H

#include "functions.h"

void edmonds_johnson(Graph stronglyConnectedDigraph);
void simple_flow(Graph stronglyConnectedDigraph, Node** higherInDegreeNodes, Node** higherOutDegreeNodes, int oddInDegreeNodeAmount, int oddOutDegreeNodeAmount);


#endif //P1_EDMONDJOHNSON_H
