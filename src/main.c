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
    // This one can be commented out to see the graph before the Edmonds and Johnson algorithm has run.
    //printGraph(ejGraph);

    // Run Edmond Johnson
    // Calculate the time taken by edmonds
    t = clock();
    edmonds_johnson(ejGraph);
    t = clock() - t;
    time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
    printf("\n\nEdmond Johnson completed - time taken: %lf\n", time_taken);
    // This one can be commented out to see the graph after the Edmonds and Johnson algorithm has run.
    //printGraph(ejGraph);

    // Generate graph for Yaxiong with a reset seed so it becomes identical
    srand(SEED);
    Graph lzGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);

    // Run Yaxiong
    // Calculate the time taken by yax
    t = clock();
    lin_zhao(lzGraph);
    t = clock() - t;
    time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
    printf("\n\nLin Zhao completed - time taken: %lf\n", time_taken);
    // This one can be commented out to see the graph after the Lin and Zhao algorithm has run.
    //printGraph(lzGraph);

    //Perform the eulerian tour and print it
    //printEulerTour(ejGraph);
    //printEulerTour(lzGraph);

    unsigned short *path = NULL;
    //int pathLength = eulerTourPath(lzGraph, &path);
    //run_visualization(&lzGraph, path, pathLength);

    return 0;
}

