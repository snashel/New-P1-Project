#include "functions.h"
#include "linZhao.h"
#include "graphGen.h"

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

Graph get_toy_graph() {
    Graph *return_graph = calloc(1, sizeof(Graph));

    return_graph->nodeArray = calloc(10, sizeof(Node));
    return_graph->arcArray = calloc(10 * MAX_ARCS, sizeof(Arc));
    return_graph->amountOfNodes = 10;

    if (return_graph == NULL || return_graph->nodeArray == NULL || return_graph->arcArray == NULL) {
        printf("could not allocate space for graph");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 10; i++) {
        return_graph->nodeArray[i].id = i;
    }

    add_arc(return_graph, 0, 1);
    return_graph->arcArray[0].length = 12;
    add_arc(return_graph, 1, 2);
    return_graph->arcArray[1].length = 2;
    add_arc(return_graph, 2, 3);
    return_graph->arcArray[2].length = 7;
    add_arc(return_graph, 3, 4);
    return_graph->arcArray[3].length = 34;
    add_arc(return_graph, 4, 5);
    return_graph->arcArray[4].length = 17;
    add_arc(return_graph, 5, 6);
    return_graph->arcArray[5].length = 42;
    add_arc(return_graph, 6, 7);
    return_graph->arcArray[6].length = 11;
    add_arc(return_graph, 7, 8);
    return_graph->arcArray[7].length = 24;
    add_arc(return_graph, 8, 9);
    return_graph->arcArray[8].length = 13;
    add_arc(return_graph, 9, 0);
    return_graph->arcArray[9].length = 34;

    return *return_graph;
}

// Add tests here: TEST("Description", 1 == 2);
int main(void) {

    Graph toyGraph = get_toy_graph();

    lin_zhao(toyGraph);

    printEulerTour(toyGraph);

    // GRAPH GENERATION
    // Graph test_graph = strongly_connected_graph();

    // run_Tarjans_algorithm(&test_graph, 7);

    // create_sc_digraph(100, 500);

    // DIJKSTRA

    // EDMOND JOHNSON

    // LIN ZHAO
    // Graph graph = strongly_connected_graph();
    // lin_zhao(graph);

    // // Test if all arcs have flow
    // for (int i = 0; i < graph.amountOfArcs; i++) {
    //     char msg[20];
    //     sprintf(msg, "Arc %d has flow", i);
    //     TEST(msg, graph.arcArray[i].flow > 0);
    // }

    // EULER TOUR

    return 0;
}
