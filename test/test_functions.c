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

Graph get_toy_graph1() {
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
Graph get_toy_graph2() {
    Graph *return_graph = calloc(1, sizeof(Graph));

    return_graph->nodeArray = calloc(10, sizeof(Node));
    return_graph->arcArray = calloc(10 * MAX_ARCS, sizeof(Arc));
    return_graph->amountOfNodes = 10;

    if (return_graph == NULL || return_graph->nodeArray == NULL || return_graph->arcArray == NULL) {
        printf("could not allocate space for graph");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 15; i++) {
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

    add_arc(return_graph, 1, 6);
    return_graph->arcArray[10].length = 37;
    add_arc(return_graph, 1, 7);
    return_graph->arcArray[11].length = 12;
    add_arc(return_graph, 2, 5);
    return_graph->arcArray[12].length = 9;
    add_arc(return_graph, 4, 9);
    return_graph->arcArray[13].length = 21;
    add_arc(return_graph, 5, 3);
    return_graph->arcArray[14].length = 18;

    return *return_graph;
}
Graph get_toy_graph3() {
    Graph *return_graph = calloc(1, sizeof(Graph));

    return_graph->nodeArray = calloc(10, sizeof(Node));
    return_graph->arcArray = calloc(10 * MAX_ARCS, sizeof(Arc));
    return_graph->amountOfNodes = 10;

    if (return_graph == NULL || return_graph->nodeArray == NULL || return_graph->arcArray == NULL) {
        printf("could not allocate space for graph");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 14; i++) {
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

    add_arc(return_graph, 2, 1);
    return_graph->arcArray[10].length = 2;
    add_arc(return_graph, 5, 4);
    return_graph->arcArray[11].length = 17;
    add_arc(return_graph, 7, 6);
    return_graph->arcArray[12].length = 11;
    add_arc(return_graph, 0, 9);
    return_graph->arcArray[13].length = 13;

    return *return_graph;
}

// Add tests here: TEST("Description", 1 == 2);
int main(void) {

    // Toygraph 1
    printf("\nToy Graph 1\n");
    Graph toyGraph1 = get_toy_graph1();

    lin_zhao(toyGraph1);

    printEulerTour(toyGraph1);

    // Toygraph 2
    printf("\nToy Graph 2\n");
    Graph toyGraph2 = get_toy_graph2();
    
    lin_zhao(toyGraph2);

    printEulerTour(toyGraph2);

    // Toygraph 3
    printf("\nToy Graph 3\n");
    Graph toyGraph3 = get_toy_graph3();
    
    lin_zhao(toyGraph3);

    printEulerTour(toyGraph3);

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
