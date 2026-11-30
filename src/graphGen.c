#include "graphGen.h"

Graph* create_sc_digraph(int amountOfNodes) {

    Graph* digraph = calloc(1,sizeof(Graph));

    if (digraph == NULL) {
        printf("ERROR ERROR EXPLODING PC \n");
        exit(EXIT_FAILURE);
    }

    digraph->amountOfNodes = amountOfNodes;

    digraph->nodeArray = calloc(amountOfNodes,sizeof(Node));
    digraph->arcArray = calloc(amountOfNodes*MAX_ARCS,sizeof(Arc));

    printf("creating spanning tree");
    spanning_tree(digraph, amountOfNodes);

    printf("making strongly connected");
    run_Tarjans_algorithm(digraph,amountOfNodes);
    //run_modified_Tarjans_algorithm(digraph, amountOfNodes);

    return digraph;

}

void add_arc(Graph* digraph, int nodeFrom, int nodeTo) {

    Node* nodeArray = digraph->nodeArray;
    Arc* arcArray = digraph->arcArray;

    //update node_array_values

    nodeArray[nodeTo] =



    //update arc values
    arcArray[digraph->amountOfArcs].nodeTo = &nodeArray[nodeTo];
    arcArray[digraph->amountOfArcs].nodeFrom = &nodeArray[nodeFrom];
    arcArray[digraph->amountOfArcs].length = rand()%MAX_ARC_LENGTH + 1;


    //update nodeFrom values in nodeArray
    nodeArray[nodeFrom].arcsOut[nodeArray[nodeFrom].amountArcsOut] = &arcArray[digraph->amountOfArcs];
    nodeArray[nodeFrom].balance--;
    nodeArray[nodeFrom].amountArcsOut++;

    //update nodeTo values in nodeArray
    nodeArray[nodeTo].arcsIn[nodeArray[nodeTo].amountArcsOut] = &arcArray[digraph->amountOfArcs];
    nodeArray[nodeTo].balance++;
    nodeArray[nodeTo].amountArcsIn++;

    //increase amount of arcs, the way this works is by the integer value in the Graph struct increases by one, for example if amountOfArcs was 0 then it increments by 1 and would therefore be 1 now, if amountOfArcs was 1 then it would still increment by 1 and would then become 2
    digraph->amountOfArcs++;
}

void spanning_tree(Graph* digraph, int amountOfNodes) {

    /*
     *step 1 add node 0 to graph
     *step 2 add next node to graph
     *step 3 connect an arc from a previously added node to the node
     *step 4 repeat until all nodes have been added
     */


    for (int i = 1; i < amountOfNodes; i++) {

        int connectFrom;
        do {
            connectFrom = rand()%i;
        }while (digraph->nodeArray[connectFrom].amountArcsOut-1 > MAX_ARCS );

        add_arc(digraph,i,connectFrom);

    }
}

void Tarjans_algorithm(Graph* digraph,int* startTime,int* low,int* Stack, bool* inStack, int* stackIndex, int* globalStartTime, int currentNode_index) {

    (*globalStartTime)++;
    startTime[currentNode_index] = *globalStartTime;
    low[currentNode_index] = startTime[currentNode_index];

    Stack[*stackIndex] = currentNode_index;
    inStack[currentNode_index] = true;
    (*stackIndex)++;


    for (int i = 0; i < digraph->nodeArray[currentNode_index].amountArcsOut;i++) {
        int nextNodeIndex = (digraph->nodeArray[currentNode_index].arcsOut[i]->nodeTo - digraph->nodeArray) / sizeof(Node);

        if (startTime[nextNodeIndex] == 0) {
            Tarjans_algorithm(digraph,startTime,low,Stack,inStack,stackIndex,globalStartTime,nextNodeIndex);
            low[currentNode_index] = fmin(low[currentNode_index],low[nextNodeIndex]);
        }
        else if (inStack[nextNodeIndex]) {
            low[currentNode_index] = fmin(low[currentNode_index],startTime[nextNodeIndex]);
        }

        while (low[currentNode_index] == startTime[currentNode_index]) {

            stackIndex--;

            int x = Stack[*stackIndex];
            Stack[*stackIndex] = 0;
            inStack[*stackIndex] = 0;

            printf("%d, ", x);

            if (x == currentNode_index) {
                printf("were in a scc\n");
                break;
            }
        }
    }
}

void run_Tarjans_algorithm(Graph* digraph, int amountOfNodes) {

    int* startTime = calloc(amountOfNodes,sizeof(int));
    int* low = calloc(amountOfNodes,sizeof(int));
    int* stack = calloc(amountOfNodes,sizeof(int));
    bool* inStack = calloc(amountOfNodes,sizeof(bool));

    int globalStartTime = 0;
    int stackIndex = 0;

    if (startTime == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    if (low == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    if (stack == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    if (inStack == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    Tarjans_algorithm(digraph,startTime,low,stack,inStack,&stackIndex,&globalStartTime,0);
}
