#include "functions.h"

#include "eulerTour.h"
#include <stdlib.h>


void printGraph(Graph graph) {

    printf("\n\n");
    printf("                ARCS                                      NODES\n");
    printf("  --------------------------------  -------------------------------------------------------\n");
    printf("  | ID  | Src | To  | Len | Flow |  | ID  | Inc | Out |    Inc Arcs     |    Out Arcs     |\n");
    printf("  --------------------------------  -------------------------------------------------------\n");
    
    for (int i = 0; i < graph.amountOfArcs; i++) {

        Arc *arc = &graph.arcArray[i];

        printf("  | %-3hu | %3hu - %-3hu | %-3hu |  %-3hu |",
            arc->id, arc->nodeFrom->id, arc->nodeTo->id, arc->length, arc->flow);

        if (i < graph.amountOfNodes) {

            Node *node = &graph.nodeArray[i];

            printf("  | %-3hu | %-3hu | %-3hu |", node->id, node->amountArcsIn, node->amountArcsOut);

            for (int in = 0; in < MAX_ARCS; in++) {

                if (in < node->amountArcsIn) printf(" %-3hu", node->arcsIn[in]->id);
                else printf("    ");
            }

            printf(" |");
            
            for (int out = 0; out < MAX_ARCS; out++) {

                if (out < node->amountArcsOut) printf(" %-3hu", node->arcsOut[out]->id);
                else printf("    ");
            }

            printf(" |");
        }
        
        else if (i == graph.amountOfNodes) printf("  -------------------------------------------------------");

        printf("\n");
    }

    printf("  --------------------------------\n");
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
 * Performs the eulerian tour and prints the tour
 * @param digraph A directed graph with flow
 */
void printEulerTour(Graph digraph) {
    unsigned short* eulerianTour;

    int totalFlow = eulerian_tour_length(digraph);
    eulerianTour = malloc(sizeof(unsigned short) * (totalFlow + 1));
    int totalLength = euler_tour(digraph, &eulerianTour);
    for (int i = 0; i <= totalFlow; i++) {
        printf("%hd-", eulerianTour[i]);
    }
    printf("\nTotal length: %d - Flow %d\n", totalLength, totalFlow);

    free(eulerianTour);
}


int eulerTourPath(Graph digraph, unsigned short **path) {

    int pathLength = eulerian_tour_length(digraph);

    *path = malloc(sizeof(unsigned short) * (pathLength + 1));
    if (*path == NULL) { printf("cant make path array\n"); exit(EXIT_FAILURE); }

    euler_tour(digraph, path);

    return pathLength + 1;
}