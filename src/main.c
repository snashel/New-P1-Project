#include "functions.h"
#include "graphGen.h"
#include "edmondJohnson.h"
#include "yaxiong.h"

int main(void)
{
    Graph graph = create_sc_digraph(140, 0);
    for(int i = 0; i < graph.amountOfNodes; i++){
        printf("Node %d id: %hu\n", i, graph.nodeArray[i].id);
    }
    // printGraph(graph);
    // printf("\n\n\n\n Edmond Johnson:\n");
    // edmond_johnson(graph);
    // printGraph(graph);
    return 0;
}

