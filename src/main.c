#include "functions.h"
#include "graphGen.h"
#include "edmondsJohnson.h"
#include "visualization.h"
#include "linZhao.h"
#include "eulerTour.h"
#include <stdlib.h>

#define NODE_AMOUNT 200
#define EXTRA_ARC_AMOUNT 500

int main(void) {

    int nodeCount = 50;
    int arcCount = 100;
    printf("  Give node and arc count - Arc count minimum 2x node count\n  Example: 30 60\n  - ");
    scanf(" %d %d", &nodeCount, &arcCount);
    
    // Generate graph for edmonds % johnson
    srand(SEED);
    Graph ejGraph = create_sc_digraph(nodeCount, arcCount);
    printf("\n\nEdmonds & Johnson seed: %d\n", SEED);
    printGraph(ejGraph);

    // Run Edmonds & Johnson
    edmonds_johnson(ejGraph);
    printf("\n\nEdmonds & Johnson completed\n");

    
    // Generate graph for Lin & Zhao with a reset seed, so it becomes identical
    srand(SEED);
    Graph lzGraph = create_sc_digraph(nodeCount, arcCount);
    printf("\n\nLin & Zhao seed: %d\n", SEED);
    printGraph(lzGraph);
    
    // Run Lin & Zhao
    lin_zhao(lzGraph);
    printf("\n\nLin & Zhao completed\n");


    //Perform the eulerian tour and print it
    //printEulerTour(ejGraph);
    //printEulerTour(lzGraph);

    run_visualization(init_state(&lzGraph));

    return 0;
}

