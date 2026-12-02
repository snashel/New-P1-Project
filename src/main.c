#include "functions.h"
#include "graphGen.h"
#include "edmondJohnson.h"
#include "yaxiong.h"

int main(void)
{
    srand(time(NULL));
    Graph graph = create_sc_digraph(14, 5);
    // printGraph(graph);
    // printf("\n\n\n\n Edmond Johnson:\n");
    // edmond_johnson(graph);
    
    printf("\n\n\n\n Yaxiong:\n");
    yaxiong(graph);
    printGraph(graph);



    return 0;
}

