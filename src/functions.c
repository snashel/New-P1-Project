#include "functions.h"

void printGraph(Graph graph){
    // Print nodes
    for (int i = 0; i < graph.amountOfNodes; i++){
        printNode(graph.nodeArray[i]);
        printf("\n\n\n");
    }
    // Print arcs
    for (int i = 0; i < graph.amountOfArcs; i++){
        printArc(graph.arcArray[i]);
        printf("\n\n\n");
    }
}

void printPath(Node* path);

void printNode(Node node){
    printf("NODE %hu", node.id);
    printf("\nDistance from source: %hu", node.distFromSrc);
    // Arcs in
    printf("\nArcs in: ");
    for (int i = 0; i < node.amountArcsIn; i++){

        printf("%hu ", node.arcsIn[i]->id);
    }
    // Arcs out
    printf("\nArcs out: ");
    for (int i = 0; i < node.amountArcsOut; i++){
        printf("%hu ", node.arcsOut[i]->id);
    }
}

void printArc(Arc arc){
    printf("\n\nARC %hu", arc.id);
    printf("\nnode %hu -> node %hu", arc.nodeFrom->id, arc.nodeTo->id);
    printf("\nlength: %hu", arc.length);
    printf("\nflow: %hu", arc.flow);
}