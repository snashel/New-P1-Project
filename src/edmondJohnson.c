//
// Created by Frede on 27-11-2026.
//

#include "edmondJohnson.h"
#include "dijkstra.h"


/**
 * This function updates the arrays with the positive or negative degree nodes and find the length of these (which would be the same)
 * @param digraph Directed graph with access to each node and the following in and out arcs
 * @param positiveDegreeNodes Array which gets updated with all nodes that has more arcs in
 * @param negativeDegreeNodes Array which gets updated with all nodes that has more arcs out
 * @param oddInDegreeNodeAmount Amount of nodes with higher in degree than out degree
 * @param oddOutDegreeNodeAmount Amount of nodes with higher out degree than in degree
 */
void odd_degree_array_construction(Graph digraph, Node ***positiveDegreeNodes, Node ***negativeDegreeNodes,
                                   int *oddInDegreeNodeAmount,
                                   int *oddOutDegreeNodeAmount) {
    for (int i = 0; i < digraph.amountOfNodes; i++) {
        if (digraph.nodeArray[i].amountArcsIn - digraph.nodeArray[i].amountArcsOut < 0) {
            (*negativeDegreeNodes)[(*oddOutDegreeNodeAmount)++] = &digraph.nodeArray[i];
        } else if (digraph.nodeArray[i].amountArcsIn - digraph.nodeArray[i].amountArcsOut > 0) {
            (*positiveDegreeNodes)[(*oddInDegreeNodeAmount)++] = &digraph.nodeArray[i];
        }
    }

    //Realloc memory to match correct one
    if (*oddInDegreeNodeAmount == 0) {
        free(positiveDegreeNodes);
        free(negativeDegreeNodes);
        positiveDegreeNodes = NULL;
        negativeDegreeNodes = NULL;
    }
    else {
        Node **tempReallocArray;
        tempReallocArray = realloc(*negativeDegreeNodes, sizeof(Node *) * *oddOutDegreeNodeAmount);
        if (tempReallocArray == NULL && *oddOutDegreeNodeAmount != 0) {
            printf("Not enough memory for reallocation of negative degree nodes array");
            exit(EXIT_FAILURE);
        }
        *negativeDegreeNodes = tempReallocArray;

        tempReallocArray = realloc(*positiveDegreeNodes, sizeof(Node *) * *oddInDegreeNodeAmount);
        if (tempReallocArray == NULL && *oddInDegreeNodeAmount != 0) {
            printf("Not enough memory for reallocation of positive degree nodes array");
            exit(EXIT_FAILURE);
        }
        *positiveDegreeNodes = tempReallocArray;
    }
}

/**
 * Checks if the graph is already even
 * @param oddInDegreeNodeAmount Amount of nodes with higher in degree than out degree
 * @param oddOutDegreeNodeAmount Amount of nodes with higher out degree than in degree
 * @return true if oddInDegreeNodeAmount and oddOutDegreeNodeAmount both are 0
 */
bool is_even_degree(Graph digraph) {
    for (int i = 0; i < digraph.amountOfNodes; i++) {
        if (digraph.nodeArray[i].amountArcsIn - digraph.nodeArray[i].amountArcsOut != 0) {
            return false;
        }
    }
    return true;
}

/**
 * Set the flow of each arc to 1
 * @param digraph A graph containing directed arcs with belonging flow
 */
void set_flow_to_one(Graph digraph) {
    for (int i = 0; i < digraph.amountOfArcs; i++) {
        digraph.arcArray[i].flow = 1;
    }
}

/**
 * Sums the flow of all arcs in a directed graph
 * @param digraph A graph containing directed arcs with belonging flow
 * @return The total flow in the graph
 */
int eulerian_tour_length(Graph digraph) {
    int totalFlow = 0;
    for (int i = 0; i < digraph.amountOfArcs; i++) {
        totalFlow += digraph.arcArray[i].flow;
    }
    return totalFlow;
}

/**
 * Finds an unbalanced node from a odd degree node array
 * @param oddDegreeNodeArray An array that contains nodes with an odd degree
 * @param arraySize The size of the oddDegreeNodeArray
 * @return An unbalanced node from the array, or NULL
 */
Node *odd_node(Node **oddDegreeNodeArray, int arraySize) {
    for (int i = 0; i < arraySize; i++) {
        int amountIn = 0, amountOut = 0;
        Node *node = oddDegreeNodeArray[i];

        for (int j = 0; j < node->amountArcsIn; j++) {
            amountIn += node->arcsIn[j]->flow;
        }
        for (int j = 0; j < node->amountArcsOut; j++) {
            amountOut += node->arcsOut[j]->flow;
        }

        if (amountIn != amountOut) {
            return node;
        }
    }

    return NULL;
}

/**
 * Adds flow between pairings of all the odd degree nodes
 * @param stronglyConnectedDigraph the graph structure with nodes and arcs
 * @param positiveDegreeNodes array of node pointers for nodes with a higher in degree than out degree
 * @param negativeDegreeNodes array of node pointers for nodes with a higher out degree than in degree
 * @param oddInDegreeNodeAmount amount of nodes in positiveDegreeNodes array
 * @param oddOutDegreeNodeAmount amount of nodes in negativeDegreeNodes array
 */
void circulation_problem(Graph stronglyConnectedDigraph, Node **positiveDegreeNodes, Node **negativeDegreeNodes,
                         int oddInDegreeNodeAmount, int oddOutDegreeNodeAmount) {

    Node *currentPositiveNode, *currentNegativeNode;

    while (1) {
        // Use the two arrays to send
        currentPositiveNode = odd_node(positiveDegreeNodes, oddInDegreeNodeAmount);
        if (currentPositiveNode == NULL) {
            printf("All positive degree nodes are now balanced \n");
        }

        currentNegativeNode = odd_node(negativeDegreeNodes, oddOutDegreeNodeAmount);
        if (currentPositiveNode == NULL) {
            printf("All negative degree nodes are now balanced \n");
        }

        // Check if all nodes now are balanced
        if (currentPositiveNode == NULL && currentNegativeNode == NULL) {
            printf("ALL NODES ARE BALANCED");
            break;
        }

        // Call dijkstra for shortest path, create array of pointers to arcs used, directional
        Arc *shortestPath[stronglyConnectedDigraph.amountOfArcs];
        int shortestPathSize = dijkstra(&stronglyConnectedDigraph, shortestPath,
                                        currentPositiveNode, currentNegativeNode, true);

        // Add flow to each arc in path
        for (int i = 0; i < shortestPathSize; i++) {
            shortestPath[i]->flow++;
        }
    }
}

void edmond_johnson(Graph stronglyConnectedDigraph) {
    int totalLength;

    // Creates two arrays for all nodes with positive or negative degree of arcs
    Node **positiveDegreeNodes = malloc(sizeof(Node *) * stronglyConnectedDigraph.amountOfNodes);
    if (positiveDegreeNodes == NULL) {
        printf("Not enough memory for allocation of positive degree nodes array");
        exit(EXIT_FAILURE);
    }
    int oddInDegreeNodeAmount = 0;

    Node **negativeDegreeNodes = malloc(sizeof(Node *) * stronglyConnectedDigraph.amountOfNodes);
    if (negativeDegreeNodes == NULL) {
        printf("Not enough memory for allocation of negative degree nodes array");
        exit(EXIT_FAILURE);
    }
    int oddOutDegreeNodeAmount = 0;

    //Sets flow to one as each arc should be traversed at least 1 time
    set_flow_to_one(stronglyConnectedDigraph);

    //Check if the graph is of even degree (the same amount of in- and outdegree arcs for each node)
    if (is_even_degree(stronglyConnectedDigraph)) {
        //Perform eulerian tour
    } else {
        //Construct the two arrays with the given graph
        odd_degree_array_construction(stronglyConnectedDigraph, &positiveDegreeNodes, &negativeDegreeNodes,
                                      &oddInDegreeNodeAmount,
                                      &oddOutDegreeNodeAmount);

        circulation_problem(stronglyConnectedDigraph, positiveDegreeNodes, negativeDegreeNodes, oddInDegreeNodeAmount, oddOutDegreeNodeAmount);
        //int* eulerianTour = malloc(sizeof(int) * eulerianTourLength(stronglyConnectedDigraph));
        //eulerianTour = eulerian_tour(stronglyConnectedDigraph, &totalLength); Perform eulerian tour
        //free(eulerianTour);
    }

    if (oddInDegreeNodeAmount != 0) {
        free(positiveDegreeNodes);
        free(negativeDegreeNodes);
    }
}


