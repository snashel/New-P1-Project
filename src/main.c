
#include "functions.h"
#include "graphGen.h"
#include "edmondsJohnson.h"
#include "visualization.h"
#include "linZhao.h"
#include "eulerTour.h"


int main(void) {

    
    // Ask the user for number of nodes and arcs.
    int nodeCount = 0, arcCount = 0;
    printf("  Give node and arc count - Arc count minimum 2x node count\n  Example: 30 60\n  - ");
    scanf(" %d %d", &nodeCount, &arcCount);

    
    // Generate graph for Edmonds & Johnson.
    srand(SEED);
    Graph ejGraph = create_sc_digraph(nodeCount, arcCount);
    printf("\n\nEdmonds & Johnson seed: %d\n", SEED);
    // Remove comment to see the graph before the Edmonds & Johnson algorithm has run.
    // printGraph(ejGraph);

    edmonds_johnson(ejGraph);  // Run Edmonds & Johnson.
    printf("\n\nEdmonds & Johnson completed\n");
    // Remove comment to see the graph after the Edmonds & Johnson algorithm has run.
    // printGraph(ejGraph);

    
    // Generate graph for Lin & Zhao, with the same seed to give identical random values.
    srand(SEED);
    Graph lzGraph = create_sc_digraph(nodeCount, arcCount);
    printf("\n\nLin & Zhao seed: %d\n", SEED);
    // Remove comment to see the graph before the Lin & Zhao algorithm has run.
    // printGraph(lzGraph);
    
    lin_zhao(lzGraph);  // Run Lin & Zhao.
    printf("\n\nLin & Zhao completed\n");
    // Remove comment to see the graph after the Lin & Zhao algorithm has run.
    // printGraph(lzGraph);


    // Perform the eulerian tour and print it.
    // printEulerTour(ejGraph);  // Edmonds & Johnson Euler tour.
    // printEulerTour(lzGraph);  // Lin & Zhao Euler tour.

    
    // Initialize the visualization structure and run it.
    // run_visualization(init_state(&ejGraph));  // Edmonds & Johnson visualization.
    // run_visualization(init_state(&lzGraph));  // Lin & Zhao visualization.

    
    return 0;
}

