#include "functions.h"
#include "linZhao.h"

// Define testing framework
#define TEST(description, condition) do { \
    if (condition) { \
        printf("[PASS] %s\n", description); \
    } else { \
        printf("[FAIL] %s\n", description); \
        printf("       Condition: %s\n", #condition); \
        printf("       File: %s, Line: %d\n", __FILE__, __LINE__); \
    } \
} while (0)
#include "graphGen.h"

// Return a standard graph we can use for testing other functions
Graph strongly_connected_graph() {
    Graph *return_graph = calloc(1, sizeof(Graph));

    return_graph->nodeArray = calloc(7, sizeof(Node));
    return_graph->arcArray = calloc(7 * MAX_ARCS, sizeof(Arc));
    return_graph->amountOfNodes = 7;

    if (return_graph == NULL || return_graph->nodeArray == NULL || return_graph->arcArray == NULL) {
        printf("could not allocate space for graph");
        exit(EXIT_FAILURE);
    }

    add_arc(return_graph, 0, 1);
    add_arc(return_graph, 2, 0);
    add_arc(return_graph, 1, 2);
    add_arc(return_graph, 2, 3);
    add_arc(return_graph, 3, 2);
    add_arc(return_graph, 1, 5);
    add_arc(return_graph, 5, 4);
    add_arc(return_graph, 4, 5);
    add_arc(return_graph, 4, 2);
    add_arc(return_graph, 1, 6);
    add_arc(return_graph, 6, 0);

    return *return_graph;
}

// Add tests here: TEST("Description", 1 == 2);
int main(void) {
    // GRAPH GENERATION
    Graph test_graph = strongly_connected_graph();

    run_Tarjans_algorithm(&test_graph, 7);

    create_sc_digraph(100, 500);

    // DIJKSTRA

    // EDMOND JOHNSON

    // LIN ZHAO
    Graph graph = strongly_connected_graph();
    lin_zhao(graph, 1);

    // Test if all arcs have flow
    for (int i = 0; i < graph.amountOfArcs; i++) {
        char msg[20];
        sprintf(msg, "Arc %d has flow", i);
        TEST(msg, graph.arcArray[i].flow > 0);
    }

    // EULER TOUR

    return 0;
}
