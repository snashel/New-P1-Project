
#pragma once

#include "functions.h"
#include "raylib.h"


#define RATIO 4
#define SCREEN_WIDTH  RATIO * 283
#define SCREEN_HEIGHT RATIO * 222


typedef struct nodepos {

    Vector2 coords;
    Vector2 velocity;
    
} NodePos;

void run_visualization(Graph *graph);
void step_graph_frame(Graph *graph, NodePos *nodesData, float deltatime);