#ifndef P1_GRAPHGEN_H
#define P1_GRAPHGEN_H

#include "functions.h"

void add_arc(Graph* digraph, int nodeFrom, int nodeTo);
void spanning_tree(Graph* digraph, int amountOfNodes);
void run_Tarjans_algorithm(Graph* digraph, int amountOfNodes);


#endif //P1_GRAPHGEN_H
