#ifndef P1_GRAPHGEN_H
#define P1_GRAPHGEN_H

#include "functions.h"

Graph create_sc_digraph(int amountOfNodes, int amountOfArcs);
void add_arc(Graph* digraph, int nodeFrom, int nodeTo);
void spanning_tree(Graph* digraph, int amountOfNodes);
void run_Tarjans_algorithm(Graph* digraph, int amountOfNodes);
void Tarjans_algorithm(Graph* digraph,int* startTime,int* low,int* Stack, bool* inStack, int* stackIndex, int* globalStartTime, int currentNode_index);

void run_modified_Tarjans_algorithm(Graph* digraph, int amountOfNodes);
void modified_Tarjans_algorithm(Graph* digraph,int* startTime,int* inverseStarttime,int* low, int* globalStartTime, int currentNode_index);

void add_random_arcs(Graph *digraph,int amountOfNodes, int amountOfArcs);
#endif //P1_GRAPHGEN_H
