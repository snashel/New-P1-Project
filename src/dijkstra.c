#include "dijkstra.h"
#include "functions.h"


// 2 different kinds of dijkstra
void lz_dijkstra(Graph *graph, int nodeFrom, int *foundPath);
void ej_dijkstra(Graph *graph, int nodeFrom, int nodeTo, int *foundPath);


/***
 * Dijkstras pathfinding algorithm, goes from node to node
 * @param *graph; the graph
 * @param **path; the array of arc pointers to store the found path in
 * @param *nodeFrom; pointer to the start node
 * @param *nodeTo; pointer to the end node
 * @param directional; if the algorithm is directional or not, EJ = true, lz = false
 * @return pathLength; amount of arcs it took to go to destination node
 */
int dijkstra(Graph *graph, Arc **path, Node *nodeFrom, Node *nodeTo, bool directional) {

    // the length and arrayn of arcs used, index based
    int foundPath[graph->amountOfNodes];
    int pathLength = 0;

    // branching based on directionality
    if (!directional) lz_dijkstra(graph, nodeFrom->id, foundPath);

    else if (directional) ej_dijkstra(graph, nodeFrom->id, nodeTo->id, foundPath);

    // current node reversing found path
    Node *currentNode = nodeTo;

    // until the destination node is found
    while (currentNode->id != nodeFrom->id) {
        
        Arc *arcUsed = &graph->arcArray[foundPath[currentNode->id]];

        if (arcUsed->nodeTo->id == currentNode->id) {
            
            currentNode = arcUsed->nodeFrom;

        } else {
            
            currentNode = arcUsed->nodeTo;
        }

        pathLength++;
    }

    // current node reversing the path
    currentNode = nodeTo;

    for (int slot = pathLength - 1; slot >= 0; slot--) {
        
        Arc* arcUsed = &graph->arcArray[foundPath[currentNode->id]];

        // placing last arcs last and first arc first
        path[slot] = arcUsed;

        // finding next arc in the path
        if (arcUsed->nodeTo == currentNode) {
            
            currentNode = arcUsed->nodeFrom;
            
        } else {
            
            currentNode = arcUsed->nodeTo;
        }
    }

    // returns the length of the path, used to iterate over the arcs later
    return pathLength;
}

/***
 * Lin Zhao version of dijkstras pathfinding algorithm
 * @param *graph; the graph
 * @param nodeFrom; id of start node
 * @param *foundPath; id array of arcs this algorithm will find
 */
void lz_dijkstra(Graph *graph, int nodeFrom, int *foundPath) {

    // declaring node count and visited/distances arrays
    int nodeCount = graph->amountOfNodes;
    bool nodeVisited[nodeCount];
    unsigned int lzWeights[nodeCount];

    // setting start values
    for (int i = 0; i < nodeCount; i++) {

        nodeVisited[i] = false;
        lzWeights[i] = UINT_MAX;
        graph->nodeArray[i].distFromSrc = SHRT_MAX;
    }

    // distance to itself is 0, and starts at nodeFrom
    lzWeights[nodeFrom] = 0;
    graph->nodeArray[nodeFrom].distFromSrc = 0;
    int currentNode = nodeFrom;

    // looping over all nodes in the graph node array
    for (int nodes = 0; nodes < nodeCount; nodes++) {

        // looping over all outgoing arcs in the node
        for (int arcOut = 0; arcOut < graph->nodeArray[currentNode].amountArcsOut; arcOut++) {

            // getting the arc pointer to store in path, and next node the arc goes to
            // calculating the possible new weight to the node from start node
            Arc *currentArc = graph->nodeArray[currentNode].arcsOut[arcOut];
            int nextNode = currentArc->nodeTo->id;
            int arcWeight = currentArc->yaxWeight;
            int possibleWeight = lzWeights[currentNode] + arcWeight;

            // if the node hasnt been visited and the weight is lower, save new weight and arc used in path
            if (!nodeVisited[nextNode] && possibleWeight <= lzWeights[nextNode]) {

                lzWeights[nextNode] = possibleWeight;
                foundPath[nextNode] = currentArc->id;
                graph->nodeArray[nextNode].distFromSrc = possibleWeight;
            }
        }


        // same as above, but on the incoming arcs in the node
        for (int arcIn = 0; arcIn < graph->nodeArray[currentNode].amountArcsIn; arcIn++) {

            Arc *currentArc = graph->nodeArray[currentNode].arcsIn[arcIn];

            // however, checks if the current arc is a residual arc, skips arc if it isnt
            if (!currentArc->residualWeight) continue;
            
            int nextNode = currentArc->nodeFrom->id;
            int arcWeight = currentArc->yaxWeight;
            int possibleWeight = lzWeights[currentNode] + arcWeight;

            if (!nodeVisited[nextNode] && possibleWeight <= lzWeights[nextNode]) {

                lzWeights[nextNode] = possibleWeight;
                foundPath[nextNode] = currentArc->id;
                graph->nodeArray[nextNode].distFromSrc = possibleWeight;
            }
        }

        // the node has been visited
        nodeVisited[currentNode] = true;

        // setting a high start weight, and then looping over all unvisited node
        // finds the node with lowest weight whos arcs to loop over
        int smallestWeight = INT_MAX;
        for (int node = 0; node < nodeCount; node++) {

            if (!nodeVisited[node] && lzWeights[node] < smallestWeight) {

                smallestWeight = lzWeights[node];
                currentNode = node;
            }
        }
    }
}

/***
 * Edmonds Johnson version of dijkstras pathfinding algorithm
 * @param *graph; the graph
 * @param nodeFrom; id of the start node
 * @param nodeTo; id of the end node
 * @param *foundPath; id array of arcs this algorithm will find
 */
void ej_dijkstra(Graph *graph, int nodeFrom, int nodeTo, int *foundPath) {

    // declaring node count and visited/distances arrays
    int nodeCount = graph->amountOfNodes;
    bool nodeVisited[nodeCount];
    int distances[nodeCount];

    // setting start values
    for (int i = 0; i < nodeCount; i++) {

        nodeVisited[i] = false;
        distances[i] = INT_MAX;
    }

    // distance to itself is 0, and starts at nodeFrom
    distances[nodeFrom] = 0;
    int currentNode = nodeFrom;

    // looping until the destination node has been found
    while (currentNode != nodeTo) {

        // looping over all outgoing arcs in the node
        for (int arc = 0; arc < graph->nodeArray[currentNode].amountArcsOut; arc++) {

            // getting the arc pointer to store in path, and next node the arc goes to
            // calculating the possible new distance to the node from the start node
            int nextNode = graph->nodeArray[currentNode].arcsOut[arc]->nodeTo->id;
            int arcLength = graph->nodeArray[currentNode].arcsOut[arc]->length;
            int possibleDistance = distances[currentNode] + arcLength;

            // if the node hasnt been visited and the distance is shorter, save new distance and arc used in path
            if (!nodeVisited[nextNode] && possibleDistance <= distances[nextNode]) {

                distances[nextNode] = possibleDistance;
                foundPath[nextNode] = graph->nodeArray[currentNode].arcsOut[arc]->id;
            }
        }
        
        // the node has been visited
        nodeVisited[currentNode] = true;
        
        // setting a high start weight, and then looping over all unvisited node
        // finds the node with lowest weight whos arcs to loop over
        int smallestDistance = INT_MAX;
        for (int node = 0; node < nodeCount; node++) {

            if (!nodeVisited[node] && distances[node] < smallestDistance) {

                smallestDistance = distances[node];
                currentNode = node;
            }
        }
    }
}
