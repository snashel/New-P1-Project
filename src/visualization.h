
#pragma once

#include "functions.h"
#include "raylib.h"

// Configs for visualization
#define SIZE_RATIO    4
#define SCREEN_WIDTH  250
#define SCREEN_HEIGHT 250

#define TEXT_SIZE 7
#define NODE_SIZE 7
#define GRAPH_SPEED 15


// Do not touch.
#define S_W SIZE_RATIO * 250
#define S_H SIZE_RATIO * 250


typedef struct nodepos {

    Vector2 coords;
    Vector2 velocity;
    
} NodePos;

void run_visualization(Graph *graph, unsigned short *path, int pathLength);
void step_graph_frame(Graph *graph, NodePos *nodesData, float deltatime);