#include "functions.h"
#include "graphGen.h"
#include "edmondJohnson.h"
// #include "visualization.h"
#include "yaxiong.h"
#include "eulerTour.h"

#define NODE_AMOUNT 5
#define EXTRA_ARC_AMOUNT 1

int main(void)
{
    // Set seed
    int seed = time(NULL);

    // Generate graph for edmond johnson
    srand(seed);
    Graph ejGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("Graph generated\n");
    printGraph(ejGraph);

    // Run Edmond Johnson
    edmond_johnson(ejGraph);
    printf("Edmond Johnson completed\n");
    printGraph(ejGraph);

    
    // Generate graph for Yaxiong with a resat seed so it becomes identical
    srand(seed);
    Graph yaxGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("Graph generated\n");
    printGraph(yaxGraph);

    // Run Yaxiong
    yaxiong(yaxGraph);
    printf("Yaxiong completed\n");

    // printGraph(ejGraph);
    printGraph(yaxGraph);

    // run_visualization(&ejGraph);

    // Run Euler tour on both graphs
    // euler_tour(ejGraph);
    // euler_tour(yaxGraph);

    return 0;
}

