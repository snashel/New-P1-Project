#ifndef P1_FUNCTIONS_H
#define P1_FUNCTIONS_H

#define MAX_ARCS 4
#define MAX_ARC_LENGTH 50
#define SEED (int)time(NULL)

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <math.h>

typedef struct node Node;
typedef struct arc Arc;
typedef struct graph Graph;

struct graph {
    Node* nodeArray;
    Arc* arcArray;
    int amountOfNodes;
    int amountOfArcs;

};

struct node {
    Arc* arcsIn[MAX_ARCS];
    Arc* arcsOut[MAX_ARCS];
    unsigned short id;
    unsigned short distFromSrc;
    unsigned short amountArcsIn;
    unsigned short amountArcsOut;
    bool isUsedInTree;
};

struct arc {
    Node* nodeFrom;
    Node* nodeTo;
    unsigned short id;
    unsigned short length;
    unsigned short flow;
    short lzWeight;
    unsigned short inTreeLabel;
    int lzR;
    bool isUsedInTree;
    bool allowResidual;
};

void printGraph(Graph graph);
void printPath(Node* path);
void printNode(Node node);
void printArc(Arc arc);
void printEulerTour(Graph digraph);
int eulerTourPath(Graph digraph, unsigned short **path);

#endif //P1_FUNCTIONS_H

