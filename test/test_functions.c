#include <assert.h>
#include "functions.h"
#include "graphGen.h"

Graph* known_graph() {

    Graph* return_graph = calloc(1,sizeof(Graph));

    return_graph->nodeArray = calloc(7,sizeof(Node));
    return_graph->arcArray = calloc(7*MAX_ARCS,sizeof(Arc));

    add_arc(return_graph,0,1);
    add_arc(return_graph,1,2);
    add_arc(return_graph,2,3);
    add_arc(return_graph,3,2);
    add_arc(return_graph,1,5);
    add_arc(return_graph,5,4);
    add_arc(return_graph,4,5);
    add_arc(return_graph,4,2);
    add_arc(return_graph,1,6);
    add_arc(return_graph,6,0);

    return return_graph;
}

int main(void)
{
    Graph* test_graph = known_graph();

    run_Tarjans_algorithm(test_graph,7);
    return 0;
}