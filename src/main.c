#include "functions.h"
#include "graphGen.h"
#include "edmondsJohnson.h"
#include "visualization.h"
#include "linZhao.h"
#include "eulerTour.h"

#define NODE_AMOUNT 1000
#define EXTRA_ARC_AMOUNT 14

int main(void)
{
    double time_taken;
    clock_t t;

    // Generate graph for edmond johnson
    srand(SEED);
    Graph ejGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("\n\nGraph generated with seed: %d\n", SEED);
    //printGraph(ejGraph);

    // Run Edmond Johnson
    // Calculate the time taken by edmonds
    t = clock();
    edmonds_johnson(ejGraph);
    t = clock() - t;
    time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
    printf("\n\nEdmond Johnson completed - time taken: %lf\n", time_taken);
    //printGraph(ejGraph);

    // Generate graph for Yaxiong with a resat seed so it becomes identical
    srand(SEED);
    Graph yaxGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);

    // Run Yaxiong
    // Calculate the time taken by yax
    t = clock();
    lin_zhao(yaxGraph, 1);
    t = clock() - t;
    time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
    printf("\n\nLin Zhao completed - time taken: %lf\n", time_taken);

    //printGraph(yaxGraph);

    //run_visualization(&ejGraph);

    //Perform the eulerian tour and print it
    //printEulerTour(ejGraph);
    //printEulerTour(yaxGraph);

    unsigned short *path = NULL;
    //int pathLength = eulerTourPath(yaxGraph, &path);
    //run_visualization(&yaxGraph, path, pathLength);

    return 0;
}

