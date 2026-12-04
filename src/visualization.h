
#pragma once

#include "functions.h"
#include "raylib.h"
#include "raymath.h"


// Configs for visualization
#define SCREEN_WIDTH  900
#define SCREEN_HEIGHT 900

#define TEXT_SIZE   30
#define NODE_SIZE   30
#define ARC_EXTEND  5
#define LINE_THICK  4
#define ARROW_SIZE  20
#define GRAPH_SPEED 15
#define EULER_WAIT  1.5f


// Do not touch.


typedef struct nodepos {

    Vector2 coords;
    Vector2 velocity;
    
} NodePos;

void run_visualization(Graph *graph, unsigned short *path, int pathLength);
void step_graph_frame(Graph *graph, NodePos *nodesData, float deltatime);
void drawCurvedLine(Vector2 nodeFromXY, Vector2 nodeToXY, Color color);
void drawEulerTourStep(NodePos *nodesData, unsigned short nodeFromID, unsigned short nodeToID);