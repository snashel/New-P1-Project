#include "functions.h"
#include "graphGen.h"
#include "edmondsJohnson.h"
#include "visualization.h"
#include "linZhao.h"
#include "eulerTour.h"

#define NODE_AMOUNT 200
#define EXTRA_ARC_AMOUNT 500

int main(void) {
    
    // Generate graph for edmond johnson
    srand(SEED);
    Graph ejGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("\n\nEdmonds & Johnson seed: %d\n", SEED);
    printGraph(ejGraph);

    // Run Edmond Johnson
    edmonds_johnson(ejGraph);
    printf("\n\nEdmonds & Johnson completed\n");

    
    // Generate graph for Yaxiong with a resat seed so it becomes identical
    srand(SEED);
    Graph lzGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("\n\nLin & Zhao seed: %d\n", SEED);
    printGraph(lzGraph);
    
    // Run Yaxiong
    lin_zhao(lzGraph);
    printf("\n\nLin & Zhao completed\n");


    //Perform the eulerian tour and print it
    //printEulerTour(ejGraph);
    //printEulerTour(yaxGraph);

    run_visualization(init_state(&lzGraph));

    return 0;
}

