
#include "visualization.h"
#include "functions.h"
#include "eulerTour.h"


int findArc(VisualState state);
void step_graph_frame(VisualState state, float deltaTime);
void drawCurvedLine(Vector2 nodeFromXY, Vector2 nodeToXY, Color color, float zoomLevel);
void drawEulerTourStep(NodePos *nodesData, unsigned short nodeFromID, unsigned short nodeToID, float zoomLevel);
void eulerTourPath(VisualState *state);

// Initializing all the state
VisualState init_state(Graph *graph) {

    // Initializing state struct
    VisualState state;
    
    state.graph = graph;

    for (unsigned int arc = 0; arc < graph->amountOfArcs; arc++) state.etSize += graph->arcArray[arc].flow;

    state.et = (unsigned short *)malloc(state.etSize * sizeof(unsigned short));
    state.etTimesVisited = (unsigned char *)calloc(graph->amountOfArcs, sizeof(unsigned char));

    state.n_x  = (float *)malloc(graph->amountOfNodes * sizeof(float));
    state.n_y  = (float *)malloc(graph->amountOfNodes * sizeof(float));
    state.n_vx = (float *)malloc(graph->amountOfNodes * sizeof(float));
    state.n_vy = (float *)malloc(graph->amountOfNodes * sizeof(float));

    if (!(state.et && state.etTimesVisited && state.n_x && state.n_y && state.n_vx && state.n_vy)) {

        printf("Failed to initialize the visual state.\n");
        exit(EXIT_FAILURE);
    }

    euler_tour(*state.graph, &state.et);
    
    for (int node = 0; node < graph->amountOfNodes; node++) {

        float randomCoord = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
        
        state.n_x[node] = SCREEN_WIDTH  * 0.5f + randomCoord;
        state.n_y[node] = SCREEN_HEIGHT * 0.5f + randomCoord;
        state.n_vx[node] = state.n_vy[node] = 1.0f;
    }
}


void run_visualization(VisualState *state) {

    srand(1);
    
    
    Vector2 pBtnC = {.x = SCREEN_WIDTH * 0.5f, .y = SCREEN_HEIGHT - BUTTON_SIZE - 3.0f};
    
    Vector2 nBtnT = {.x = pBtnC.x + (5.0f + BUTTON_SIZE * 3.0f), .y = pBtnC.y},
            nBtnR = {.x = pBtnC.x + (5.0f + BUTTON_SIZE), .y = pBtnC.y + BUTTON_SIZE},
            nBtnL = {.x = pBtnC.x + (5.0f + BUTTON_SIZE), .y = pBtnC.y - BUTTON_SIZE};
            
    Vector2 lBtnT = {.x = pBtnC.x - (5.0f + BUTTON_SIZE * 3.0f), .y = pBtnC.y},
            lBtnR = {.x = pBtnC.x - (5.0f + BUTTON_SIZE), .y = pBtnC.y + BUTTON_SIZE},
            lBtnL = {.x = pBtnC.x - (5.0f + BUTTON_SIZE), .y = pBtnC.y - BUTTON_SIZE};

    Vector2 tBtnC = {.x = 3.0f + BUTTON_SIZE, .y = SCREEN_HEIGHT * 0.5f};

    Vector2 iBtnT = {.x = tBtnC.x, .y = tBtnC.y - (5.0f + BUTTON_SIZE * 3.0f)},
            iBtnR = {.x = tBtnC.x + BUTTON_SIZE, .y = tBtnC.y - (5.0f + BUTTON_SIZE)},
            iBtnL = {.x = tBtnC.x - BUTTON_SIZE, .y = tBtnC.y - (5.0f + BUTTON_SIZE)};

    Vector2 dBtnT = {.x = tBtnC.x, .y = tBtnC.y + (5.0f + BUTTON_SIZE * 3.0f)},
            dBtnR = {.x = tBtnC.x - BUTTON_SIZE, .y = tBtnC.y + (5.0f + BUTTON_SIZE)},
            dBtnL = {.x = tBtnC.x + BUTTON_SIZE, .y = tBtnC.y + (5.0f + BUTTON_SIZE)};

    Vector2 rBtnC = {.x = pBtnC.x + (5.0f * 2 + BUTTON_SIZE * 4.0f), .y = pBtnC.y};

    Vector2 bBtnC = {.x = pBtnC.x - (5.0f * 2 + BUTTON_SIZE * 4.0f), .y = pBtnC.y};

    Vector2 ziBtnC = {.x = tBtnC.x, .y = tBtnC.y + (5.0f * 2.0f + BUTTON_SIZE * 5.0f)};

    Vector2 zoBtnC = {.x = tBtnC.x, .y = tBtnC.y + (5.0f * 3.0f + BUTTON_SIZE * 7.0f)};


    float timer = 0.0f;
    float totalVelocity = 1.0f;
    float deltaTime = 0.0f;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "P1 - Graph");
    SetTargetFPS(60);
    
    while (!WindowShouldClose()) {

        deltaTime = GetFrameTime() > 0.05f ? 0.05f : GetFrameTime();
        timer += deltaTime;

        if (totalVelocity) step_graph_frame(*state, deltaTime);
        
        if (totalVelocity && timer >= 1.0f) {

            timer -= 1.0f;
            totalVelocity = 0.0f;
            
            for (int i = 0; i < graph->amountOfNodes; i++) {
                
                totalVelocity += fabs(nodesData->velocity.x);
                totalVelocity += fabs(nodesData->velocity.y);
            }
        }
        
        if (showing && !paused && timer >= waitTimes[waitIndex]) {

            timer -= waitTimes[waitIndex];
            
            if (!reversed && pathIndex < pathLength - 1) {
                
                pathIndex++;
                int arc = findArc(graph, path[pathIndex - 1], path[pathIndex]);
                totalArcLength += graph->arcArray[arc].length;
                if (!timesVisited[arc]) arcsCleared++; 
                timesVisited[arc]++;
            }
            else if (reversed && pathIndex > 0) {

                pathIndex--;
                int arc = findArc(graph, path[pathIndex], path[pathIndex + 1]);
                totalArcLength -= graph->arcArray[arc].length;
                timesVisited[arc]--;
                if (!timesVisited[arc]) arcsCleared--;
            }
            
        }

        mouseCoords = GetMousePosition();

        if (pressedButton != NOTHING && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

            switch (pressedButton) {

                case NEXT:
                    if (CheckCollisionPointTriangle(mouseCoords, nBtnL, nBtnR, nBtnT) && pathIndex < pathLength - 1 && showing) {
        
                        pathIndex++;
                        int arc = findArc(graph, path[pathIndex - 1], path[pathIndex]);
                        totalArcLength += graph->arcArray[arc].length;
                        if (!timesVisited[arc]) arcsCleared++; 
                        timesVisited[arc]++;
                    }
                    break;

                case PREVIOUS:
                    if (CheckCollisionPointTriangle(mouseCoords, lBtnR, lBtnT, lBtnL) && pathIndex > 0 && showing) {
        
                        pathIndex--;
                        int arc = findArc(graph, path[pathIndex], path[pathIndex + 1]);
                        totalArcLength -= graph->arcArray[arc].length;
                        timesVisited[arc]--;
                        if (!timesVisited[arc]) arcsCleared--;
                    }
                    break;

                case PAUSE:
                    if (CheckCollisionPointCircle(mouseCoords, pBtnC, BUTTON_SIZE) && showing) {
        
                        pressedButton = NOTHING;
                    }
                    break;

                case INCR:
                    if (CheckCollisionPointTriangle(mouseCoords, iBtnT, iBtnL, iBtnR) && waitIndex > 0) {
        
                        waitIndex--;
                    }
                    break;

                case DECR:
                    if (CheckCollisionPointTriangle(mouseCoords, dBtnR, dBtnT, dBtnL) && waitIndex < waitMax - 1) {
        
                        waitIndex++;
                    }
                    break;

                case PATH:
                    if (CheckCollisionPointCircle(mouseCoords, tBtnC, BUTTON_SIZE)) {
        
                        showing = !showing;
                        printf(" toggled showing\n");
                    }
                    break;

                case RESET:
                    if (CheckCollisionPointCircle(mouseCoords, rBtnC, BUTTON_SIZE)) {
        
                        pathIndex = 0;
                        totalArcLength = 0;
                        arcsCleared = 0;
                        for (int arcs = 0; arcs < graph->amountOfArcs; arcs++) timesVisited[arcs] = 0;
                    }
                    break;

                case REVERSE:
                    if (CheckCollisionPointCircle(mouseCoords, bBtnC, BUTTON_SIZE)) {
        
                        reversed = !reversed;
                    }
                    break;

                case ZOOM_IN:
                    if (CheckCollisionPointCircle(mouseCoords, ziBtnC, BUTTON_SIZE) && zoomLevel < 10.0f) {
        
                        zoomLevel += 0.05f;
                        totalVelocity = 1.0f;
                    }
                    break;

                case ZOOM_OUT:
                    if (CheckCollisionPointCircle(mouseCoords, zoBtnC, BUTTON_SIZE) && zoomLevel > 0.1f) {
        
                        zoomLevel -= 0.05f;
                        totalVelocity = 1.0f;
                    }
                    break;
                
                case NODE:
                    break;

                    
                case NOTHING:
                    break;
            }

            paused = (paused && pressedButton == NOTHING) ? false : true;
            pressedButton = NOTHING;
            timer = 0.1f;
        }

        else if (pressedButton == NODE) {
            
            nodesData[movedNodeID].coords = mouseCoords;
            totalVelocity = 1.0f;
            if (!paused) paused = true;
        }
            
        else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {

            pressedButton = NOTHING;
            if      (CheckCollisionPointCircle(mouseCoords, pBtnC, BUTTON_SIZE))    pressedButton = PAUSE;
            else if (CheckCollisionPointCircle(mouseCoords, tBtnC, BUTTON_SIZE))    pressedButton = PATH;
            else if (CheckCollisionPointCircle(mouseCoords, rBtnC, BUTTON_SIZE))    pressedButton = RESET;
            else if (CheckCollisionPointCircle(mouseCoords, bBtnC, BUTTON_SIZE))    pressedButton = REVERSE;
            else if (CheckCollisionPointCircle(mouseCoords, ziBtnC, BUTTON_SIZE))   pressedButton = ZOOM_IN;
            else if (CheckCollisionPointCircle(mouseCoords, zoBtnC, BUTTON_SIZE))   pressedButton = ZOOM_OUT;
            else if (CheckCollisionPointTriangle(mouseCoords, nBtnT, nBtnL, nBtnR)) pressedButton = NEXT;
            else if (CheckCollisionPointTriangle(mouseCoords, lBtnT, lBtnR, lBtnL)) pressedButton = PREVIOUS;
            else if (CheckCollisionPointTriangle(mouseCoords, iBtnT, iBtnL, iBtnR)) pressedButton = INCR;
            else if (CheckCollisionPointTriangle(mouseCoords, dBtnR, dBtnT, dBtnL)) pressedButton = DECR;
            else {
                for (int node = 0; node < graph->amountOfNodes; node++) {
        
                    if (CheckCollisionPointCircle(mouseCoords, nodesData[node].coords, NODE_RADIUS * zoomLevel)) {
        
                        pressedButton = NODE;
                        movedNodeID = node;
                    } 
                }
            }
        }

        if (pathIndex && showing) {
            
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
            drawCurvedLine(nodesData[nodeFrom].coords, nodesData[nodeTo].coords, (showing && timesVisited[i] > 0) ? GREEN : BLACK, zoomLevel);
        }

        for (int i = 0; i < graph->amountOfNodes; i++) {
            
            DrawCircle(nodesData[i].coords.x, nodesData[i].coords.y, NODE_RADIUS * zoomLevel, BLUE);
            DrawText(TextFormat("%d", i), nodesData[i].coords.x - NODE_RADIUS * zoomLevel * 0.5f + 1, nodesData[i].coords.y - NODE_RADIUS * zoomLevel * 0.5f + 1, NUMBER_SIZE * zoomLevel, BLACK);
        }

        if (nodeFromID != nodeToID) drawEulerTourStep(nodesData, nodeFromID, nodeToID, zoomLevel);

        DrawText(TextFormat(" Total length:  %d", totalArcLength), 10, 10, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Arc length:   %d", totalArcLength != 0 ? graph->arcArray[findArc(graph, path[pathIndex - 1], path[pathIndex])].length : 0), 10, 10 + INFO_SIZE, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Arcs visited: %d / %d", pathIndex, pathLength - 1), 10, 10 + INFO_SIZE * 2, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Arcs cleared: %d / %d", arcsCleared, graph->amountOfArcs), 10, 10 + INFO_SIZE * 3, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Zoom level:  %.2f", zoomLevel), 10, 10 + INFO_SIZE * 4.0f, INFO_SIZE, BLACK);
        if (paused) DrawText("PAUSED", SCREEN_WIDTH / 2 - 50, 10, INFO_SIZE, BLACK);

        DrawCircle(pBtnC.x, pBtnC.y, BUTTON_SIZE, paused == true ? RED : GREEN);
        DrawTriangle(nBtnT, nBtnL, nBtnR, BLACK);
        DrawTriangle(lBtnT, lBtnR, lBtnL, BLACK);
        DrawCircle(bBtnC.x, bBtnC.y, BUTTON_SIZE, reversed == true ? RED : GREEN);
        DrawText("R", rBtnC.x - BUTTON_SIZE, rBtnC.y - BUTTON_SIZE, BUTTON_SIZE * 2.0f, BLACK);

        DrawCircle(tBtnC.x, tBtnC.y, BUTTON_SIZE, showing == true ? GREEN : RED);
        DrawText(TextFormat("%.3f s", waitTimes[waitIndex]), tBtnC.x + (5.0f + BUTTON_SIZE), tBtnC.y - INFO_SIZE * 0.5f, INFO_SIZE, BLACK);
        DrawTriangle(iBtnT, iBtnL, iBtnR, BLACK);
        DrawTriangle(dBtnR, dBtnT, dBtnL, BLACK);

        DrawRectangle(zoBtnC.x - BUTTON_SIZE, zoBtnC.y - BUTTON_SIZE / 8.0f, BUTTON_SIZE * 2.0f, BUTTON_SIZE / 4.0f, BLACK);
        DrawRectangle(ziBtnC.x - BUTTON_SIZE, ziBtnC.y - BUTTON_SIZE / 8.0f, BUTTON_SIZE * 2.0f, BUTTON_SIZE / 4.0f, BLACK);
        DrawRectangle(ziBtnC.x - BUTTON_SIZE / 8.0f, ziBtnC.y - BUTTON_SIZE, BUTTON_SIZE / 4.0f, BUTTON_SIZE * 2.0f, BLACK);
        
        EndDrawing();
    }

    CloseWindow();
}

int findArc(VisualState state) {

    int arcIndex;
    
    for (unsigned short arc = 0; arc < state.graph->nodeArray[nodeFromID].amountArcsOut; arc++) {

        if (state.graph->nodeArray[nodeFromID].arcsOut[arc]->nodeTo->id == nodeToID) {

            arcIndex = state.graph->nodeArray[nodeFromID].arcsOut[arc]->id;
        }
    }
    return arcIndex;
}


void step_graph_frame(VisualState state, float deltaTime) {

    float gravity = 0.20f;
    float damping = 0.03f;
    float restSpeed = 0.2f;

    float typicalRest = 0.0f;
    Arc *arcArray = state.graph->arcArray;
    
    for (int edge = 0; edge < graph->amountOfArcs; edge++) {

        typicalRest += arcArray[edge].length * ARC_EXTEND * zoomLevel;
    }

    typicalRest /= graph->amountOfArcs;
    
    float nodeRepulsion = NODE_PUSH * zoomLevel * typicalRest * typicalRest;

    float *n_x = state.n_x;
    float *n_y = state.n_y;
    float *n_vx = state.n_vx;
    float *n_vy = state.n_vy;
    
    for (int nodeFrom = 0; nodeFrom < graph->amountOfNodes; nodeFrom++) {
        
        for (int nodeTo = nodeFrom + 1; nodeTo < graph->amountOfNodes; nodeTo++) {

            Vector2 coordsTo   = {.x = n_x[nodeTo], .y = n_y[nodeTo]};
            Vector2 coordsFrom = {.x = n_x[nodeFrom], .y = n_y[nodeFrom]};
            
            Vector2 difference = Vector2Subtract(coordsTo, coordsFrom);
            float distance = sqrtf(Vector2LengthSqr(difference) + 400.0f);

            float repulsionForce = (nodeRepulsion / (distance * distance)) * deltaTime;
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

        float stretch = distance - graph->arcArray[edge].length * ARC_EXTEND * zoomLevel;
        float pullForce = NODE_PUSH * zoomLevel * stretch;

        Vector2 changedVelocity = Vector2Scale(difference, (pullForce / distance) * deltaTime);

        nodesData[nodeFrom].velocity = Vector2Add(nodesData[nodeFrom].velocity, changedVelocity);
        nodesData[nodeTo].velocity = Vector2Subtract(nodesData[nodeTo].velocity, changedVelocity);
    }

    Vector2 screenCenter = { SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f };
    float slowdown = powf(damping, deltaTime);
    float restspeedSquared = restSpeed * restSpeed;

    for (int node = 0; node < graph->amountOfNodes; node++) {

        Vector2 screenCenterDirection = Vector2Subtract(screenCenter, nodesData[node].coords);
        nodesData[node].velocity = Vector2Add(nodesData[node].velocity, Vector2Scale(screenCenterDirection, gravity * deltaTime));

        nodesData[node].velocity = Vector2Scale(nodesData[node].velocity, slowdown);

        if (Vector2LengthSqr(nodesData[node].velocity) < restspeedSquared) {
            
            nodesData[node].velocity = Vector2Zero();
        }

        nodesData[node].coords = Vector2Add(nodesData[node].coords, Vector2Scale(nodesData[node].velocity, deltaTime));
    }
}

void drawCurvedLine(Vector2 nodeFromXY, Vector2 nodeToXY, Color color, float zoomLevel) {

    Vector2 difference = Vector2Subtract(nodeToXY, nodeFromXY);
    float distance = Vector2Length(difference) + 0.0001f;
    
    Vector2 middle = Vector2Lerp(nodeFromXY, nodeToXY, 0.5f);
    Vector2 direction = Vector2Scale(difference, 1.0f / distance);
    Vector2 perpendicular = { direction.y, -direction.x };

    float curveStrength = distance * 0.25f;
    Vector2 dragPoint = Vector2Add(middle, Vector2Scale(perpendicular, curveStrength));

    DrawSplineSegmentBezierQuadratic(nodeFromXY, dragPoint, nodeToXY, LINE_THICK * zoomLevel, color);

    Vector2 lineMiddle = Vector2Lerp(middle, dragPoint, 0.5f);
    Vector2 arrowBottom = Vector2Subtract(lineMiddle, Vector2Scale(direction, ARROW_SIZE * zoomLevel));
    Vector2 arrowLeft = Vector2Add(arrowBottom, Vector2Scale(perpendicular, ARROW_SIZE * 0.5f * zoomLevel));
    Vector2 arrowRight = Vector2Subtract(arrowBottom, Vector2Scale(perpendicular, ARROW_SIZE * 0.5f * zoomLevel));

    DrawTriangle(lineMiddle, arrowLeft, arrowRight, color);
}

void drawEulerTourStep(NodePos *nodesData, unsigned short nodeFromID, unsigned short nodeToID, float zoomLevel) {

    drawCurvedLine(nodesData[nodeFromID].coords, nodesData[nodeToID].coords, GOLD, zoomLevel);
    DrawCircle(nodesData[nodeFromID].coords.x, nodesData[nodeFromID].coords.y, NODE_RADIUS * zoomLevel, RED );
    DrawCircle(nodesData[ nodeToID ].coords.x, nodesData[ nodeToID ].coords.y, NODE_RADIUS * zoomLevel, GREEN);
    DrawText(TextFormat("%d", nodeFromID), nodesData[nodeFromID].coords.x - NODE_RADIUS * zoomLevel * 0.5f + 1, nodesData[nodeFromID].coords.y - NODE_RADIUS * zoomLevel * 0.5f + 1, NUMBER_SIZE * zoomLevel, BLACK);
    DrawText(TextFormat("%d",  nodeToID ), nodesData[ nodeToID ].coords.x - NODE_RADIUS * zoomLevel * 0.5f + 1, nodesData[ nodeToID ].coords.y - NODE_RADIUS * zoomLevel * 0.5f + 1, NUMBER_SIZE * zoomLevel, BLACK);
    
}