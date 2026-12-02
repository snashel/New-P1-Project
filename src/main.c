#include "functions.h"
#include "graphGen.h"
#include "edmondJohnson.h"
#include "yaxiong.h"

int main(void)
{
    srand(0);
    Graph graph = create_sc_digraph(3, 0);
    printGraph(graph);
    
    printf("Edmond Johnson: \n\n");
    yaxiong(graph);
    printGraph(graph);
    return 0;
}

