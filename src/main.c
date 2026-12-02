#include "functions.h"
#include "graphGen.h"
#include "edmondJohnson.h"
#include "yaxiong.h"

int main(void)
{
    srand(0);
    Graph graph = create_sc_digraph(140, 0);
    printGraph(graph);
    printf("\n\n\n\n Copy of graph:\n");
    Graph copyGraph = graph;
    edmond_johnson(copyGraph);
    printGraph(copyGraph);
    return 0;
}

