#include "edmondsJohnson.h"
#include "dijkstra.h"

/**
 * Checks if the graph is already even
 * @param oddInDegreeNodeAmount Amount of nodes with higher in degree than out degree
 * @param oddOutDegreeNodeAmount Amount of nodes with higher out degree than in degree
 * @return true if oddInDegreeNodeAmount and oddOutDegreeNodeAmount both are 0
 */
bool is_even_degree(Graph digraph) {
    for (int i = 0; i < digraph.amountOfNodes; i++) {
        if (digraph.nodeArray[i].amountArcsIn != digraph.nodeArray[i].amountArcsOut) {
            return false;
        }
    }
    return true;
}

/**
 * Set the flow of each arc to 1
 * @param graph A graph containing arcs with belonging flow
 */
void set_flow_to_one(Graph graph) {
    for (int i = 0; i < graph.amountOfArcs; i++) {
        graph.arcArray[i].flow = 1;
    }
}

/**
 * This function updates the arrays with the higher in- or out-degree nodes and find the length of these (which would be the same)
 * @param digraph Directed graph with access to each node and the following in and out arcs
 * @param higherInDegreeNodes Array which gets updated with all nodes that has more arcs in
 * @param higherOutDegreeNodes Array which gets updated with all nodes that has more arcs out
 * @param oddInDegreeNodeAmount Amount of nodes with higher in degree than out degree
 * @param oddOutDegreeNodeAmount Amount of nodes with higher out degree than in degree
 */
void odd_degree_array_construction(Graph digraph, Node **higherInDegreeNodes, Node **higherOutDegreeNodes,
                                   int *oddInDegreeNodeAmount,
                                   int *oddOutDegreeNodeAmount) {
    for (int i = 0; i < digraph.amountOfNodes; i++) {
        if (digraph.nodeArray[i].amountArcsIn - digraph.nodeArray[i].amountArcsOut < 0) {
            higherOutDegreeNodes[(*oddOutDegreeNodeAmount)++] = &digraph.nodeArray[i];
        } else if (digraph.nodeArray[i].amountArcsIn - digraph.nodeArray[i].amountArcsOut > 0) {
            higherInDegreeNodes[(*oddInDegreeNodeAmount)++] = &digraph.nodeArray[i];
        }
    }

    //Realloc memory to match correct one
    Node **tempReallocArray;
    tempReallocArray = realloc(higherInDegreeNodes, sizeof(Node *) * *oddInDegreeNodeAmount);
    if (tempReallocArray == NULL && *oddInDegreeNodeAmount != 0) {
        printf("Not enough memory for reallocation of higher in-degree nodes array");
        exit(EXIT_FAILURE);
    }
    higherInDegreeNodes = tempReallocArray;

    tempReallocArray = realloc(higherOutDegreeNodes, sizeof(Node *) * *oddOutDegreeNodeAmount);
    if (tempReallocArray == NULL && *oddOutDegreeNodeAmount != 0) {
        printf("Not enough memory for reallocation of higher out-degree nodes array");
        exit(EXIT_FAILURE);
    }
    higherOutDegreeNodes = tempReallocArray;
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
 * @param higherInDegreeNodes array of node pointers for nodes with a higher in degree than out degree
 * @param higherOutDegreeNodes array of node pointers for nodes with a higher out degree than in degree
 * @param oddInDegreeNodeAmount Amount of nodes with higher in degree than out degree
 * @param oddOutDegreeNodeAmount Amount of nodes with higher out degree than in degree
 */
void circulation_problem(Graph stronglyConnectedDigraph, Node **higherInDegreeNodes, Node **higherOutDegreeNodes,
                         int oddInDegreeNodeAmount, int oddOutDegreeNodeAmount) {
    Node *currentHigherInDegreeNode, *currentHigherOutDegreeNode;

    while (1) {
        // Use the two arrays to send
        currentHigherInDegreeNode = odd_node(higherInDegreeNodes, oddInDegreeNodeAmount);
        currentHigherOutDegreeNode = odd_node(higherOutDegreeNodes, oddOutDegreeNodeAmount);

        // Check if all nodes now are balanced
        if (currentHigherInDegreeNode == NULL && currentHigherOutDegreeNode == NULL) {
            break;
        }

        // Call dijkstra for shortest path, create array of pointers to arcs used, directional
        Arc *shortestPath[stronglyConnectedDigraph.amountOfArcs];
        int shortestPathSize = dijkstra(&stronglyConnectedDigraph, shortestPath,
                                        currentHigherInDegreeNode, currentHigherOutDegreeNode, true);

        // Add flow to each arc in path
        for (int i = 0; i < shortestPathSize; i++) {
            shortestPath[i]->flow++;
        }
    }
}

void edmonds_johnson(Graph stronglyConnectedDigraph) {
    //Sets flow to one as each arc should be traversed at least 1 time
    set_flow_to_one(stronglyConnectedDigraph);
    
    //Check if the graph is not of even degree (the same amount of in- and outdegree arcs for each node)
    if (!is_even_degree(stronglyConnectedDigraph)) {
        // Creates two arrays for all nodes with a higher in-degree or out-degree
        Node **higherInDegreeNodes = malloc(sizeof(Node *) * stronglyConnectedDigraph.amountOfNodes);
        if (higherInDegreeNodes == NULL) {
            printf("Not enough memory for allocation of higher in-degree nodes array");
            exit(EXIT_FAILURE);
        }
        int oddInDegreeNodeAmount = 0; //Amount of nodes in higherInDegreeNodes

        Node **higherOutDegreeNodes = malloc(sizeof(Node *) * stronglyConnectedDigraph.amountOfNodes);
        if (higherOutDegreeNodes == NULL) {
            printf("Not enough memory for allocation of higher out-degree nodes array");
            exit(EXIT_FAILURE);
        }
        int oddOutDegreeNodeAmount = 0; //Amount of nodes in higherOutDegreeNodes

        //Construct the two arrays with the given graph and realloc to correct size
        odd_degree_array_construction(stronglyConnectedDigraph, higherInDegreeNodes, higherOutDegreeNodes,
                                      &oddInDegreeNodeAmount,
                                      &oddOutDegreeNodeAmount);

        circulation_problem(stronglyConnectedDigraph, higherInDegreeNodes, higherOutDegreeNodes, oddInDegreeNodeAmount,
                            oddOutDegreeNodeAmount);

        free(higherInDegreeNodes);
        free(higherOutDegreeNodes);
    }
}
