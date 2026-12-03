
#include "visualization.h"


void run_visualization(Graph *graph) {

    srand(1);
    
    NodePos *nodesData = (NodePos *)malloc(graph->amountOfNodes * sizeof(NodePos));

    for (int i = 0; i < graph->amountOfNodes; i++) {

        float randX = ((float)rand() / (float)RAND_MAX) * 2.0f - 50.0f;
        float randY = ((float)rand() / (float)RAND_MAX) * 2.0f - 50.0f;
        
        nodesData[i].coords.x = (float)S_W / 2 + randX;
        nodesData[i].coords.y = (float)S_H / 2 + randY;

        nodesData[i].velocity.x = 0.0f;
        nodesData[i].velocity.y = 0.0f;
    }
    
    InitWindow(S_W, S_H, "P1 - Graph");
    SetTargetFPS(60);

    float radius = SIZE_RATIO * NODE_SIZE + 0.0f;
    int textSize = SIZE_RATIO * TEXT_SIZE;
    
    while (!WindowShouldClose()) {

        float deltatime = GetFrameTime() > 0.05f ? 0.05f : GetFrameTime();
        step_graph_frame(graph, nodesData, deltatime * GRAPH_SPEED);
        
        BeginDrawing();

        ClearBackground(WHITE);
        
        for (int i = 0; i < graph->amountOfArcs; i++) {

            unsigned short nodeFrom = graph->arcArray[i].nodeFrom->id;
            unsigned short nodeTo = graph->arcArray[i].nodeTo->id;
            
            DrawLineEx(nodesData[nodeFrom].coords, nodesData[nodeTo].coords, 1.0f * SIZE_RATIO, BLACK);
            
            int textX = ((nodesData[nodeTo].coords.x + nodesData[nodeFrom].coords.x) / 2);
            int textY = ((nodesData[nodeTo].coords.y + nodesData[nodeFrom].coords.y) / 2);

            DrawCircle(textX, textY, radius / 2, YELLOW);
            DrawText(TextFormat("%d", graph->arcArray[i].length), textX - radius / 2 + 3, textY - radius / 2 + 3, textSize, BLACK);
        }

        for (int i = 0; i < graph->amountOfNodes; i++) {
            
            DrawCircle(nodesData[i].coords.x, nodesData[i].coords.y, radius * 3 / 4, BLUE);
            DrawText(TextFormat("%d", i), nodesData[i].coords.x - radius / 2 + 1, nodesData[i].coords.y - radius / 2 + 1, textSize, BLACK);
        }
        
        EndDrawing();
    }

    CloseWindow();
}


void step_graph_frame(Graph *graph, NodePos *nodesData, float deltatime) {

    float edgeSpring = 0.80f;
    float gravity = 0.20f;
    float damping = 0.02f;
    float restSpeed = 0.5f;

    
    float typicalRest = 0.0f;
    
    for (int edge = 0; edge < graph->amountOfArcs; edge++) {

        typicalRest += graph->arcArray[edge].length * SIZE_RATIO;
    }

    typicalRest /= graph->amountOfArcs;
    
    float nodeRepulsion = edgeSpring * typicalRest * typicalRest;

    
    for (int nodeFrom = 0; nodeFrom < graph->amountOfNodes; nodeFrom++) {
        
        for (int nodeTo = nodeFrom + 1; nodeTo < graph->amountOfNodes; nodeTo++) {

            float dx = nodesData[nodeTo].coords.x - nodesData[nodeFrom].coords.x;
            float dy = nodesData[nodeTo].coords.y - nodesData[nodeFrom].coords.y;

            float squaredDistance = (dx * dx) + (dy * dy) + 400.0f;
            float distance = sqrtf(squaredDistance);

            float repulsionForce = nodeRepulsion / distance;
            float fx = (dx / distance) * repulsionForce;
            float fy = (dy / distance) * repulsionForce;

            nodesData[nodeFrom].velocity.x -= fx * deltatime;
            nodesData[nodeFrom].velocity.y -= fy * deltatime;
            nodesData[ nodeTo ].velocity.x += fx * deltatime;
            nodesData[ nodeTo ].velocity.y += fy * deltatime;
        }
    }

    for (int edge = 0; edge < graph->amountOfArcs; edge++) {

        unsigned short nodeFrom = graph->arcArray[edge].nodeFrom->id;
        unsigned short nodeTo = graph->arcArray[edge].nodeTo->id;

        float dx = nodesData[nodeTo].coords.x - nodesData[nodeFrom].coords.x;
        float dy = nodesData[nodeTo].coords.y - nodesData[nodeFrom].coords.y;

        float distance = sqrtf(dx * dx + dy * dy) + 0.0001f;

        float stretch = distance - graph->arcArray[edge].length * SIZE_RATIO;
        float pullForce = edgeSpring * stretch;

        float fx = (dx / distance) * pullForce;
        float fy = (dy / distance) * pullForce;

        nodesData[nodeFrom].velocity.x += fx * deltatime;
        nodesData[nodeFrom].velocity.y += fy * deltatime;
        nodesData[ nodeTo ].velocity.x -= fx * deltatime;
        nodesData[ nodeTo ].velocity.y -= fy * deltatime;
    }

    float slowdown = powf(damping, deltatime);

    for (int i = 0; i < graph->amountOfNodes; i++) {

        float *nodeX  = &nodesData[i].coords.x;
        float *nodeY  = &nodesData[i].coords.y;
        float *nodeVX = &nodesData[i].velocity.x;
        float *nodeVY = &nodesData[i].velocity.y;

        *nodeVX -= (*nodeX - (float)S_W / 2) * gravity * deltatime;
        *nodeVY -= (*nodeY - (float)S_H / 2) * gravity * deltatime;

        *nodeVX *= slowdown;
        *nodeVY *= slowdown;

        float squaredSpeed = *nodeVX * *nodeVX + *nodeVY * *nodeVY;
        
        if (squaredSpeed < restSpeed * restSpeed) {
            
            *nodeVX = 0;
            *nodeVY = 0;
        }

        *nodeX += *nodeVX * deltatime;
        *nodeY += *nodeVY * deltatime;
    }
}