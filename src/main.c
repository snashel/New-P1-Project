#include "functions.h"
#include "graphGen.h"
#include "edmondJohnson.h"

int main(void)
{
    Graph graph = create_sc_digraph(3, 0);
    printGraph(graph);
    
    printf("Edmond Johnson: \n\n");
    edmond_johnson(graph);
    printGraph(graph);
    return 0;
}

