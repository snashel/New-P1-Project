
#include "visualization.h"


void run_visualization(Graph *graph, unsigned short *path, int pathLength) {

    srand(1);

    for (int i = 0; i < pathLength; i++) printf(" - %d", path[i]);
    printf("\n");
    
    NodePos *nodesData = (NodePos *)malloc(graph->amountOfNodes * sizeof(NodePos));

    for (int node = 0; node < graph->amountOfNodes; node++) {

        float randX = ((float)rand() / (float)RAND_MAX) * 2.0f - 50.0f;
        float randY = ((float)rand() / (float)RAND_MAX) * 2.0f - 50.0f;
        
        nodesData[node].coords.x = SCREEN_WIDTH  * 0.5f + randX;
        nodesData[node].coords.y = SCREEN_HEIGHT * 0.5f + randY;
        nodesData[node].velocity = Vector2One();
    }
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "P1 - Graph");
    SetTargetFPS(60);

    int pathIndex = 0;
    unsigned short nodeFromID = 0;
    unsigned short nodeToID   = 0;
    int totalArcLength = 0;

    Vector2 mouseCoords = { 0.0f, 0.0f };
    unsigned short movedNodeID;
    bool moveNode   = false;
    
    bool clickPause = false;
    Vector2 pBtnC = {.x = SCREEN_WIDTH * 0.5f, .y = SCREEN_HEIGHT - BUTTON_SIZE - 3.0f};
    
    bool clickNext = false;
    Vector2 nBtnT = {.x = pBtnC.x + (5.0f + BUTTON_SIZE * 3.0f), .y = pBtnC.y},
            nBtnR = {.x = pBtnC.x + (5.0f + BUTTON_SIZE), .y = pBtnC.y + BUTTON_SIZE},
            nBtnL = {.x = pBtnC.x + (5.0f + BUTTON_SIZE), .y = pBtnC.y - BUTTON_SIZE};
            
    bool clickLast = false;
    Vector2 lBtnT = {.x = pBtnC.x - (5.0f + BUTTON_SIZE * 3.0f), .y = pBtnC.y},
            lBtnR = {.x = pBtnC.x - (5.0f + BUTTON_SIZE), .y = pBtnC.y + BUTTON_SIZE},
            lBtnL = {.x = pBtnC.x - (5.0f + BUTTON_SIZE), .y = pBtnC.y - BUTTON_SIZE};

    printf(" Next: T(%f,%f) - L(%f,%f) - R(%f,%f)\n", nBtnT.x, nBtnT.y, nBtnL.x, nBtnL.y, nBtnR.x, nBtnR.y);
    printf(" Last: T(%f,%f) - L(%f,%f) - R(%f,%f)\n", lBtnT.x, lBtnT.y, lBtnL.x, lBtnL.y, lBtnR.x, lBtnR.y);
            
    bool paused = true;

    float timer = 0.0f;
    float totalVelocity = 1.0f;
    
    while (!WindowShouldClose()) {

        float deltatime = GetFrameTime() > 0.05f ? 0.05f : GetFrameTime();
        timer += deltatime;

        if (totalVelocity) step_graph_frame(graph, nodesData, deltatime * GRAPH_SPEED);
        
        if (totalVelocity && timer >= 1.0f) {

            timer -= 1.0f;
            totalVelocity = 0.0f;
            
            for (int i = 0; i < graph->amountOfNodes; i++) {
                
                totalVelocity += nodesData->velocity.x;
                totalVelocity += nodesData->velocity.y;
            }
        }
        
        if (!totalVelocity && timer >= EULER_WAIT && pathIndex < pathLength - 1 && !paused) {

            pathIndex++;
            timer -= EULER_WAIT;
            totalArcLength += arcLength(graph, path[pathIndex - 1], path[pathIndex]);
        }

        mouseCoords = GetMousePosition();

        if (moveNode) {

            nodesData[movedNodeID].coords = mouseCoords;
            totalVelocity = 1.0f;
            
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) moveNode = false;
        }

        else if (clickNext) {

            if (CheckCollisionPointTriangle(mouseCoords, nBtnL, nBtnR, nBtnT) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && pathIndex < pathLength - 1) {

                pathIndex++;
                totalArcLength += arcLength(graph, path[pathIndex - 1], path[pathIndex]);
                clickNext = false;
                timer = 0.1f;
                paused = true;
            }
            else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) clickNext = false;
        }

        else if (clickLast) {

            if (CheckCollisionPointTriangle(mouseCoords, lBtnR, lBtnT, lBtnL) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && pathIndex > 0) {

                pathIndex--;
                totalArcLength -= arcLength(graph, path[pathIndex], path[pathIndex + 1]);
                clickLast = false;
                timer = 0.1f;
                paused = true;
            }
            else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) clickLast = false;
        }

        else if (clickPause) {

            if (CheckCollisionPointCircle(mouseCoords, pBtnC, BUTTON_SIZE) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

                clickPause = false;
                paused = paused == true ? false : true;
                timer = 0.1f;
            }
            else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) clickPause = false;
        }
        
        else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {

            if (CheckCollisionPointTriangle(mouseCoords, nBtnL, nBtnR, nBtnT)) clickNext = true;
            else if (CheckCollisionPointTriangle(mouseCoords, lBtnR, lBtnT, lBtnL)) clickLast = true;
            else if (CheckCollisionPointCircle(mouseCoords, pBtnC, BUTTON_SIZE)) clickPause = true;
            else {
                for (int node = 0; node < graph->amountOfNodes; node++) {
        
                    if (CheckCollisionPointCircle(mouseCoords, nodesData[node].coords, NODE_RADIUS)) {
        
                        moveNode = true;
                        movedNodeID = node;
                        paused = true;
                    } 
                }
            }
        }

        if (pathIndex) {
            
            nodeFromID = path[pathIndex - 1];
            nodeToID   = path[pathIndex];
        } 
        else {
            
            nodeFromID = nodeToID = 0;
        }
        
        BeginDrawing();

        ClearBackground(RAYWHITE);
        
        for (int i = 0; i < graph->amountOfArcs; i++) {

            unsigned short nodeFrom = graph->arcArray[i].nodeFrom->id;
            unsigned short nodeTo = graph->arcArray[i].nodeTo->id;
            drawCurvedLine(nodesData[nodeFrom].coords, nodesData[nodeTo].coords, BLACK);
        }

        for (int i = 0; i < graph->amountOfNodes; i++) {
            
            DrawCircle(nodesData[i].coords.x, nodesData[i].coords.y, NODE_RADIUS, BLUE);
            DrawText(TextFormat("%d", i), nodesData[i].coords.x - NODE_RADIUS * 0.5f + 1, nodesData[i].coords.y - NODE_RADIUS * 0.5f + 1, TEXT_SIZE, BLACK);
        }

        if (nodeFromID != nodeToID) drawEulerTourStep(nodesData, nodeFromID, nodeToID);

        DrawText(TextFormat("Total length:  %d", totalArcLength), 10, 10, TEXT_SIZE, BLACK);
        DrawText(TextFormat(" Arc length:   %d", totalArcLength != 0 ? arcLength(graph, path[pathIndex - 1], path[pathIndex]) : 0), 10, 10 + TEXT_SIZE, TEXT_SIZE, BLACK);
        DrawText(TextFormat(" Arcs cleared: %d / %d", pathIndex, pathLength - 1), 10, 10 + TEXT_SIZE * 2, TEXT_SIZE, BLACK);
        if (paused) DrawText("PAUSED", SCREEN_WIDTH / 2 - 50, 10, TEXT_SIZE, BLACK);

        DrawCircle(pBtnC.x, pBtnC.y, BUTTON_SIZE, paused == true ? RED : GREEN);
        DrawTriangle(nBtnT, nBtnL, nBtnR, BLACK);
        DrawTriangle(lBtnT, lBtnR, lBtnL, BLACK);   
        
        EndDrawing();
    }

    CloseWindow();
}

int arcLength(Graph *graph, unsigned short nodeFromID, unsigned short nodeToID) {

    int arcLength;
    
    for (unsigned short arc = 0; arc < graph->nodeArray[nodeFromID].amountArcsOut; arc++) {

        if (graph->nodeArray[nodeFromID].arcsOut[arc]->nodeTo->id == nodeToID) {

            arcLength = graph->nodeArray[nodeFromID].arcsOut[arc]->length;
        }
    }

    return arcLength;
}


void step_graph_frame(Graph *graph, NodePos *nodesData, float deltatime) {

    float gravity = 0.20f;
    float damping = 0.02f;
    float restSpeed = 0.2f;

    float typicalRest = 0.0f;
    
    for (int edge = 0; edge < graph->amountOfArcs; edge++) {

        typicalRest += graph->arcArray[edge].length * ARC_EXTEND;
    }

    typicalRest /= graph->amountOfArcs;
    
    float nodeRepulsion = NODE_PUSH * typicalRest * typicalRest;

    
    for (int nodeFrom = 0; nodeFrom < graph->amountOfNodes; nodeFrom++) {
        
        for (int nodeTo = nodeFrom + 1; nodeTo < graph->amountOfNodes; nodeTo++) {

            Vector2 difference = Vector2Subtract(nodesData[nodeTo].coords, nodesData[nodeFrom].coords);
            float distance = sqrtf(Vector2LengthSqr(difference) + 400.0f);

            float repulsionForce = (nodeRepulsion / (distance * distance)) * deltatime;
            Vector2 changedVelocity = Vector2Scale(difference, repulsionForce); 

            nodesData[nodeFrom].velocity = Vector2Subtract(nodesData[nodeFrom].velocity, changedVelocity);
            nodesData[nodeTo].velocity = Vector2Add(nodesData[nodeTo].velocity, changedVelocity);
        }
    }

    for (int edge = 0; edge < graph->amountOfArcs; edge++) {

        unsigned short nodeFrom = graph->arcArray[edge].nodeFrom->id;
        unsigned short nodeTo = graph->arcArray[edge].nodeTo->id;

        Vector2 difference = Vector2Subtract(nodesData[nodeTo].coords, nodesData[nodeFrom].coords);
        float distance = Vector2Length(difference) + 0.0001f;

        float stretch = distance - graph->arcArray[edge].length * ARC_EXTEND;
        float pullForce = NODE_PUSH * stretch;

        Vector2 changedVelocity = Vector2Scale(difference, (pullForce / distance) * deltatime);

        nodesData[nodeFrom].velocity = Vector2Add(nodesData[nodeFrom].velocity, changedVelocity);
        nodesData[nodeTo].velocity = Vector2Subtract(nodesData[nodeTo].velocity, changedVelocity);
    }

    Vector2 screenCenter = { SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f };
    float slowdown = powf(damping, deltatime);
    float restspeedSquared = restSpeed * restSpeed;

    for (int node = 0; node < graph->amountOfNodes; node++) {

        Vector2 screenCenterDirection = Vector2Subtract(screenCenter, nodesData[node].coords);
        nodesData[node].velocity = Vector2Add(nodesData[node].velocity, Vector2Scale(screenCenterDirection, gravity * deltatime));

        nodesData[node].velocity = Vector2Scale(nodesData[node].velocity, slowdown);

        if (Vector2LengthSqr(nodesData[node].velocity) < restspeedSquared) {
            
            nodesData[node].velocity = Vector2Zero();
        }

        nodesData[node].coords = Vector2Add(nodesData[node].coords, Vector2Scale(nodesData[node].velocity, deltatime));
    }
}

void drawCurvedLine(Vector2 nodeFromXY, Vector2 nodeToXY, Color color) {

    Vector2 difference = Vector2Subtract(nodeToXY, nodeFromXY);
    float distance = Vector2Length(difference) + 0.0001f;
    
    Vector2 middle = Vector2Lerp(nodeFromXY, nodeToXY, 0.5f);
    Vector2 direction = Vector2Scale(difference, 1.0f / distance);
    Vector2 perpendicular = { direction.y, -direction.x };

    float curveStrength = distance * 0.25f;
    Vector2 dragPoint = Vector2Add(middle, Vector2Scale(perpendicular, curveStrength));

    DrawSplineSegmentBezierQuadratic(nodeFromXY, dragPoint, nodeToXY, LINE_THICK, color);

    Vector2 lineMiddle = Vector2Lerp(middle, dragPoint, 0.5f);
    Vector2 arrowBottom = Vector2Subtract(lineMiddle, Vector2Scale(direction, ARROW_SIZE));
    Vector2 arrowLeft = Vector2Add(arrowBottom, Vector2Scale(perpendicular, ARROW_SIZE * 0.5f));
    Vector2 arrowRight = Vector2Subtract(arrowBottom, Vector2Scale(perpendicular, ARROW_SIZE * 0.5f));

    DrawTriangle(lineMiddle, arrowLeft, arrowRight, color);
}

void drawEulerTourStep(NodePos *nodesData, unsigned short nodeFromID, unsigned short nodeToID) {

    drawCurvedLine(nodesData[nodeFromID].coords, nodesData[nodeToID].coords, GOLD);
    DrawCircle(nodesData[nodeFromID].coords.x, nodesData[nodeFromID].coords.y, NODE_RADIUS, RED );
    DrawCircle(nodesData[ nodeToID ].coords.x, nodesData[ nodeToID ].coords.y, NODE_RADIUS, GREEN);
    DrawText(TextFormat("%d", nodeFromID), nodesData[nodeFromID].coords.x - NODE_RADIUS * 0.5f + 1, nodesData[nodeFromID].coords.y - NODE_RADIUS * 0.5f + 1, TEXT_SIZE, BLACK);
    DrawText(TextFormat("%d",  nodeToID ), nodesData[ nodeToID ].coords.x - NODE_RADIUS * 0.5f + 1, nodesData[ nodeToID ].coords.y - NODE_RADIUS * 0.5f + 1, TEXT_SIZE, BLACK);
    
}