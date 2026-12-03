#include "functions.h"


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