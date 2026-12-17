#include "functions.h"
#include "graphGen.h"
#include "edmondsJohnson.h"
#include "visualization.h"
#include "linZhao.h"
#include "eulerTour.h"

#define NODE_AMOUNT 200
#define EXTRA_ARC_AMOUNT 500

int main(void)
{
    // Generate graph for edmond johnson
    srand(SEED);
    Graph ejGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("\n\nGraph generated with seed: %d\n", SEED);
    printGraph(ejGraph);

    // Run Edmond Johnson
    edmonds_johnson(ejGraph);
    printf("\n\nEdmond Johnson completed\n");
    //printGraph(ejGraph);

    // Generate graph for Yaxiong with a resat seed so it becomes identical
    srand(SEED);
    Graph lzGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);

    // Run Yaxiong
    lin_zhao(lzGraph);
    printf("\n\nYaxiong completed\n");

    printGraph(lzGraph);

    //Perform the eulerian tour and print it
    //printEulerTour(ejGraph);
    //printEulerTour(yaxGraph);

    run_visualization(init_state(&lzGraph));

    return 0;
}

