#include "functions.h"
#include "graphGen.h"

int main(void)
{
    Graph graph = create_sc_digraph(2, 0);
    printGraph(graph);
    printf("\n\n\n\n Copy of graph:\n");
    Graph copyGraph = graph;
    printGraph(copyGraph);
    return 0;
}

