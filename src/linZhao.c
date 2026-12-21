#include "linZhao.h"
#include "dijkstra.h"

void lin_zhao(Graph graph){
    // Step 1: Set initial solution
    for (int i = 0; i < graph.amountOfArcs; i++){
        graph.arcArray[i].lzR = graph.arcArray[i].length;
    }

    // Initial arc (s,t), doesn't matter which since all are unfeasible.
    Arc* currArcPtr = &graph.arcArray[0];
    // Step 2: Check status of arcs (in while loop condition)
    while (currArcPtr->flow == 0) {
        // Step 3: Form cycle and change flow
        // Get shortest path from s to t
        Arc* path[graph.amountOfArcs];
        int pathSize = dijkstra(&graph, path, currArcPtr->nodeTo, currArcPtr->nodeFrom, false);
        // Cycle created by shortestPath(s,t) + (t,s)

        // Change flow for each arc in cycle. +1 flow if arc follows direction of (t,s), -1 flow if not
        // currArc gets +1 flow always
        currArcPtr->flow++;
        // Change flow for rest of the arcs in cycle
        Node* previousNodePtr = currArcPtr->nodeTo;
        for (int i = 0; i < pathSize; i++){
            // If the arc goes FROM the previous node, it follows the directions of (t,s)
            if (path[i]->nodeFrom == previousNodePtr){
                path[i]->flow++;
                previousNodePtr = path[i]->nodeTo;
            } 
            // If the arc goes TO the previous node, it's going against the direction of (t,s)
            else if (path[i]->nodeTo == previousNodePtr){
                path[i]->flow--;
                previousNodePtr = path[i]->nodeFrom;
            } 
            
            else {
                printf("linZhao error: Shortest path is not continuous");
                return;
            }
        }

        // Step 4: Calculate arc values
        Arc* unfeasibleArcPtr = &graph.arcArray[0];
        for (int i = 0; i < graph.amountOfArcs; i++){
            Arc* iterArc = &graph.arcArray[i];
            // R(i,j) = min{d(i), d(t)} + R(i, j) - min{d(j), d(t)};
            int iDelta = fmin(iterArc->nodeFrom->distFromSrc, currArcPtr->nodeFrom->distFromSrc);
            int jDelta = fmin(iterArc->nodeTo->distFromSrc, currArcPtr->nodeFrom->distFromSrc);
            iterArc->lzR = iDelta + iterArc->lzR - jDelta;

            // Adjust weight according to flow
            switch (iterArc->flow)
            {
            case 0:
                iterArc->lzWeight = 0;
                iterArc->allowResidual = false;
                // Save an unfeasible arc for later
                unfeasibleArcPtr = iterArc;
                break;
            case 1:
                iterArc->lzWeight = iterArc->lzR;
                iterArc->allowResidual = false;
                break;
            default:
                iterArc->lzWeight = 0;
                iterArc->allowResidual = true;
                break;
            }
        }
        // Also part of step 2, pick new unfeasible arc
        currArcPtr = unfeasibleArcPtr;
    }
}