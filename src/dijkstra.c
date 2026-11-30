//
// Created by Frede on 27-11-2026.
//

#include "dijkstra.h"
#include "functions.h"



void yaxDijkstra(Graph *graph, int nodeFrom, int *foundPath);
void ejDijkstra(Graph *graph, int nodeFrom, int nodeTo, int *foundPath);


int dijkstra(Graph *graph, Arc **path, Node *nodeFrom, Node *nodeTo, bool directional) {

    
    int foundPath[graph->amountOfArcs];
    int pathLength;

    
    if (directional) yaxDijkstra(graph, nodeFrom->id, foundPath);

    else if (!directional) ejDijkstra(graph, nodeFrom->id, nodeTo->id, foundPath);

    
    int currentNode = graph->nodeArray[nodeTo->id].id;

    while (foundPath[currentNode] != NULL) {
        
        Arc* arcUsed = arcUsedToReachNode[currentNode->id];

        if (arcUsed->nodeTo == currentNode) {
            currentNode = arcUsed->nodeFrom;
        } else {
            currentNode = arcUsed->nodeTo;
        }

        amountOfArcsOnPath++;
    }

    if (amountOfArcsOnPath == 0) {
        return true;   /* target is the source, or unreachable */
    }


    path->arcs = malloc(amountOfArcsOnPath * sizeof(Arc*));

    if (path->arcs == NULL) {
        return false;
    }

    path->amountOfArcs = amountOfArcsOnPath;


    /* pass 2: fill the array from the back, so it ends up in source -> target order */
    currentNode = &graph->nodeArray[targetNodeId];

    for (int slot = amountOfArcsOnPath - 1; slot >= 0; slot--) {
        Arc* arcUsed = arcUsedToReachNode[currentNode->id];

        path->arcs[slot] = arcUsed;

        if (arcUsed->nodeTo == currentNode) {
            currentNode = arcUsed->nodeFrom;
        } else {
            currentNode = arcUsed->nodeTo;
        }
    }

    return pathLength;
}


void yaxDijkstra(Graph *graph, int nodeFrom, int *foundPath) {

    int nodeCount = graph->amountOfNodes;

    bool nodeVisited[nodeCount];
    int distances[nodeCount];

    for (int i = 0; i < nodeCount; i++) {

        nodeVisited[i] = false;
        distances[i] = INT_MAX;
        graph->nodeArray[i].distFromSrc = INT_MAX;
    }

    distances[nodeFrom] = 0;

    int currentNode = nodeFrom;

    for (int nodes = 0; nodes < nodeCount; nodes++) {

        for (int arcOut = 0; arcOut < graph->nodeArray[currentNode].amountArcsOut; arcOut++) {

            Arc *currentArc = graph->nodeArray[currentNode].arcsIn[arcOut];
            int nextNode = currentArc->nodeTo->id;
            int arcWeight = currentArc->yaxWeight;
            int possibleWeight = distances[currentNode] + arcWeight;

            if (!nodeVisited[nextNode] && possibleWeight <= distances[nextNode]) {

                distances[nextNode] = possibleWeight;
                foundPath[nextNode] = currentArc->id;
                graph->nodeArray[nextNode].distFromSrc = possibleWeight;
            }
        }

        for (int arcIn = 0; arcIn < graph->nodeArray[currentNode].amountArcsIn; arcIn++) {

            Arc *currentArc = graph->nodeArray[currentNode].arcsIn[arcIn];
            
            if (!currentArc->residualWeight) continue;
            
            int nextNode = currentArc->nodeFrom->id;
            int arcWeight = currentArc->yaxWeight;
            int possibleWeight = distances[currentNode] + arcWeight;

            if (!nodeVisited[nextNode] && possibleWeight <= distances[nextNode]) {

                distances[nextNode] = possibleWeight;
                foundPath[nextNode] = currentArc->id;
                graph->nodeArray[nextNode].distFromSrc = possibleWeight;
            }
        }

        nodeVisited[currentNode] = true;

        int smallestDistance = INT_MAX;

        for (int node = 0; node < nodeCount; node++) {

            if (!nodeVisited[node] && distances[node] < smallestDistance) {

                smallestDistance = distances[node];
                currentNode = node;
            }
        }
    }
}

void ejDijkstra(Graph *graph, int nodeFrom, int nodeTo, int *foundPath) {

    int nodeCount = graph->amountOfNodes;

    bool nodeVisited[nodeCount];
    int distances[nodeCount];

    for (int i = 0; i < nodeCount; i++) {

        nodeVisited[i] = false;
        distances[i] = INT_MAX;
    }

    distances[nodeFrom] = 0;

    int currentNode = nodeFrom;

    while (currentNode != nodeTo) {

        for (int arc = 0; arc < graph->nodeArray[currentNode].amountArcsOut; arc++) {

            int nextNode = graph->nodeArray[currentNode].arcsOut[arc]->nodeTo->id;
            int arcLength = graph->nodeArray[currentNode].arcsOut[arc]->length;
            int possibleLength = distances[currentNode] + arcLength;

            if (!nodeVisited[nextNode] && possibleLength <= distances[nextNode]) {

                distances[nextNode] = possibleLength;
                foundPath[nextNode] = currentNode;
            }
        }

        nodeVisited[currentNode] = true;

        int smallestDistance = INT_MAX;

        for (int node = 0; node < nodeCount; node++) {

            if (!nodeVisited[node] && distances[node] < smallestDistance) {

                smallestDistance = distances[node];
                currentNode = node;
            }
        }
    }
}
