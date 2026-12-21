#include "graphGen.h"
#define MAX_ATTEMPTS 20
#define ROAD_CHANCE 0.5
/**
 *
 * @param amountOfNodes amount of nodes in the graph
 * @param amountOfArcs set to 0 to get a sc digraph, set to a number to add random arcs to the digraph after its strongly connected
 * @return
 */
Graph create_sc_digraph(int amountOfNodes, int amountOfArcs) {
    // create graph with empty places
    Graph *digraph = calloc(1, sizeof(Graph));

    digraph->amountOfNodes = amountOfNodes;

    digraph->nodeArray = calloc(amountOfNodes, sizeof(Node));
    digraph->arcArray = calloc(amountOfNodes * MAX_ARCS, sizeof(Arc));

    if (digraph == NULL || digraph->nodeArray == NULL || digraph->arcArray == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    // printf("creating spanning tree\n");
    spanning_tree(digraph, amountOfNodes);

    // printf("making strongly connected\n");
    run_modified_Tarjans_algorithm(digraph, amountOfNodes);

    //add this if graph is not strongly connected
    //printf("test if graph is sc\n");
    //run_Tarjans_algorithm(digraph, amountOfNodes);


    // printf("adding random arcs");
    add_random_arcs(digraph,amountOfNodes,amountOfArcs);

    return *digraph;
}

void add_arc(Graph *digraph, int nodeFrom, int nodeTo) {
    Node *nodeArray = digraph->nodeArray;
    Arc *arcArray = digraph->arcArray;

    //update arc values
    arcArray[digraph->amountOfArcs].nodeTo = &nodeArray[nodeTo];
    arcArray[digraph->amountOfArcs].nodeFrom = &nodeArray[nodeFrom];
    arcArray[digraph->amountOfArcs].id = digraph->amountOfArcs;

    //check if opposite arc exists, cause then length should be the same
    bool update_length = true;

    for (int i = 0; i < nodeArray[nodeTo].amountArcsOut;i++) {
        if (nodeArray[nodeTo].arcsOut[i]->nodeTo->id == nodeFrom) {

            update_length = false;
            arcArray[digraph->amountOfArcs].length = nodeArray[nodeTo].arcsOut[i]->length;
            break;
        }
    }

    if (update_length) {
        arcArray[digraph->amountOfArcs].length = rand() % MAX_ARC_LENGTH + 1;
    }


    //update nodeFrom values in nodeArray
    nodeArray[nodeFrom].arcsOut[nodeArray[nodeFrom].amountArcsOut] = &arcArray[digraph->amountOfArcs];
    nodeArray[nodeFrom].amountArcsOut++;

    //update nodeTo values in nodeArray
    nodeArray[nodeTo].arcsIn[nodeArray[nodeTo].amountArcsIn] = &arcArray[digraph->amountOfArcs];
    nodeArray[nodeTo].amountArcsIn++;
    //printf("adding arc from %d to %d \n", nodeFrom,nodeTo);

    //increase amount of arcs, the way this works is by the integer value in the Graph struct increases by one, for example if amountOfArcs was 0 then it increments by 1 and would therefore be 1 now, if amountOfArcs was 1 then it would still increment by 1 and would then become 2
    digraph->amountOfArcs++;
}

void spanning_tree(Graph *digraph, int amountOfNodes) {
    /*
     *step 1 add node 0 to graph
     *step 2 add next node to graph
     *step 3 connect an arc from a previously added node to the node
     *step 4 repeat until all nodes have been added
     */

    for (int i = 1; i < amountOfNodes; i++) {
        int connectFrom;
        do {
            connectFrom = rand() % i;
        } while (digraph->nodeArray[connectFrom].amountArcsOut == MAX_ARCS);

        digraph->nodeArray[i].id = i;
        add_arc(digraph, connectFrom, i);

        //chance to add an arc going opposite direction

        double chance = (double) rand() / RAND_MAX;

        if (chance < ROAD_CHANCE && digraph->nodeArray[connectFrom].amountArcsOut != MAX_ARCS) // if the attempt succeeds 4 times, then it tries to add a 5 in arc which is impossible
        {
            add_arc(digraph,i,connectFrom);
        }

    }
}

void run_Tarjans_algorithm(Graph *digraph, int amountOfNodes) {
    //initializing the empty arrays used in the algorithm

    int *startTime = calloc(amountOfNodes, sizeof(int));
    int *low = calloc(amountOfNodes, sizeof(int));
    int *stack = calloc(amountOfNodes, sizeof(int));
    bool *inStack = calloc(amountOfNodes, sizeof(bool));

    int globalStartTime = 0;
    int stackIndex = 0;

    if (startTime == NULL || low == NULL || stack == NULL || inStack == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    Tarjans_algorithm(digraph, startTime, low, stack, inStack, &stackIndex, &globalStartTime, 0);

    free(startTime);
    free(low);
    free(stack);
    free(inStack);
}

void Tarjans_algorithm(Graph *digraph, int *startTime, int *low, int *Stack, bool *inStack, int *stackIndex,
                       int *globalStartTime, int currentNode_index) {
    //we update the startTime and low arrays for the node
    //starttime does not change and is a reference for low
    //low is an array that does change and gets updated when finding an scc

    (*globalStartTime)++;
    startTime[currentNode_index] = *globalStartTime;
    low[currentNode_index] = startTime[currentNode_index];

    //the stack is most recent nodes added not in an scc
    Stack[*stackIndex] = currentNode_index;
    inStack[currentNode_index] = true;
    (*stackIndex)++;


    for (int i = 0; i < digraph->nodeArray[currentNode_index].amountArcsOut; i++) {
        //get the next node, pointer arithmetic works that way
        int nextNodeIndex = (digraph->nodeArray[currentNode_index].arcsOut[i]->nodeTo - digraph->nodeArray);

        //if a new node is found
        if (startTime[nextNodeIndex] == 0) {
            Tarjans_algorithm(digraph, startTime, low, Stack, inStack, stackIndex, globalStartTime, nextNodeIndex);

            //updates the low value if the next node has a lower low value
            low[currentNode_index] = fmin(low[currentNode_index], low[nextNodeIndex]);
        } else if (inStack[nextNodeIndex]) {
            //if the arc loops back to a node then the low value for the current nodes
            //because of the updating low value in the code above, all nodes that have a path from nextNodeIndex to current node gets added into an scc
            low[currentNode_index] = fmin(low[currentNode_index], startTime[nextNodeIndex]);
        }
    }
    //this segment runs when we've checked all arcs from the node and segments it into scc
    //check instack commenting as well,
    //if the values are equal we know that this is the "root" of the scc, (root is not an official term, placeholder name)
    //by root, i mean all nodes that this connects to (not already in an scc) are a part of this nodes scc
    while (low[currentNode_index] == startTime[currentNode_index]) {
        //grab latest node added to stack, and remove it from the stack
        (*stackIndex)--;

        int x = Stack[*stackIndex];
        Stack[*stackIndex] = 0;
        inStack[*stackIndex] = 0;

        printf("%d, ", x);

        //repeat until the top node in the stack is the "root" node
        if (x == currentNode_index) {
            printf("\n");
            break;
        }
    }
}

void run_modified_Tarjans_algorithm(Graph *digraph, int amountOfNodes) {
    //initializing the empty arrays used in the algorithm

    int *startTime = calloc(amountOfNodes, sizeof(int));
    int *inverseStartTime = calloc(amountOfNodes+1, sizeof(int));
    int *low = calloc(amountOfNodes, sizeof(int));

    int globalStartTime = 0;

    if (startTime == NULL || inverseStartTime == NULL || low == NULL) {
        printf("could not allocate");
        exit(EXIT_FAILURE);
    }

    modified_Tarjans_algorithm(digraph, startTime, inverseStartTime, low, &globalStartTime, 0);

    //remember to free
    free(startTime);
    free(inverseStartTime);
    free(low);
}

void modified_Tarjans_algorithm(Graph *digraph, int *startTime, int *inverseStarttime, int *low, int *globalStartTime,
                                int currentNode_index) {
    /*
     *follows Tarjans algorithm
     *then instead of segmenting into strongly connected components it does these steps
     *get a value x between [node starttime, globalstarttime]
     *get a value y between [0,node starttime]
     *then get the nodes associated with those starttime values
     *addan arc between the nodes
     *
     *
     */

    //read Tarjans algorithm for a through explanation
    (*globalStartTime)++;
    startTime[currentNode_index] = *globalStartTime;
    low[currentNode_index] = startTime[currentNode_index];

    inverseStarttime[*globalStartTime] = currentNode_index;

    for (int i = 0; i < digraph->nodeArray[currentNode_index].amountArcsOut; i++) {
        int nextNodeIndex = digraph->nodeArray[currentNode_index].arcsOut[i]->nodeTo->id;

        if (startTime[nextNodeIndex] == 0) {
            modified_Tarjans_algorithm(digraph, startTime, inverseStarttime, low, globalStartTime, nextNodeIndex);
        }
        low[currentNode_index] = fmin(low[currentNode_index], low[nextNodeIndex]);
        // we no longer need to check if instack since the stack is gone
    }

    //when discovering an scc
    if (low[currentNode_index] == startTime[currentNode_index] && currentNode_index != 0) {
        int x, y;

        //choose a node that has room in outgoing arc in the scc
        //we use x as a placeholder for the starttime value
        do {
            int random_value = rand() % (((*globalStartTime) - startTime[currentNode_index]) + 1); //off by 1 error

            x = startTime[currentNode_index] + random_value;
        } while (digraph->nodeArray[inverseStarttime[x]].amountArcsOut == MAX_ARCS);

        //get a node that has a spot NOT in the scc
        do {
            y = rand() % startTime[currentNode_index];
        } while (digraph->nodeArray[inverseStarttime[y]].amountArcsIn == MAX_ARCS);

        //add the found arc
        add_arc(digraph, inverseStarttime[x], inverseStarttime[y]);

        //update the low value so that we know the node is connected to whichever node NOT in the scc
        low[currentNode_index] = y;
    }
}

void add_random_arcs(Graph *digraph,int amountOfNodes, int amountOfArcs) {

    int randomNodeFrom,randomNodeTo;

    //grabs a random nodefrom and nodeto with free slots
    //if none is found after MAX_ATTEMPTS quit
    int maxAmount = amountOfArcs-digraph->amountOfArcs;

    if (maxAmount < 0) {
        printf("No extra arcs has been added, total amount is %d\n",digraph->amountOfArcs);
    }

    int stopCounter = 0;

    for (int i = 0; i < maxAmount;i++) {

        do {
            randomNodeFrom = rand()%amountOfNodes;
            stopCounter++;
        }while (digraph->nodeArray[randomNodeFrom].amountArcsOut == MAX_ARCS && stopCounter < MAX_ATTEMPTS);

        do {
            randomNodeTo = rand()%amountOfNodes;
            stopCounter++;
        }while ((digraph->nodeArray[randomNodeTo].amountArcsIn == MAX_ARCS || randomNodeFrom == randomNodeTo) &&  stopCounter < MAX_ATTEMPTS);

        if (stopCounter >= MAX_ATTEMPTS) {
            printf("Error! Too many arcs. Max is ~4x node amount.\n");
            exit(EXIT_FAILURE);
        }

        bool arcExists = false;

        //ensure that an arc doesn't already exist
        for (int a = 0; a < digraph->nodeArray[randomNodeFrom].amountArcsOut; a++) {
            if (digraph->nodeArray[randomNodeFrom].arcsOut[a]->nodeTo->id == randomNodeTo) {
                arcExists = true;
                i--;
                break;
            }
        }

        if (!arcExists) {
            add_arc(digraph,randomNodeFrom,randomNodeTo);
            stopCounter = 0;
        }
    }


}