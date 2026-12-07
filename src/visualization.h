
#pragma once

#include "functions.h"
#include "raylib.h"
#include "raymath.h"


// Configs for visualization
#define SCREEN_WIDTH  1200  // int;   Pixels the tall way
#define SCREEN_HEIGHT 900  // int;   Pixels the long way

#define TEXT_SIZE   30     // int;   Pixels height i assume? 
#define NODE_RADIUS 30.0f  // float; Node radius
#define ARC_EXTEND  5.0f   // float; Arc length graph multiplier
#define LINE_THICK  4.0f   // float; Line thickness (idk if pixels)
#define ARROW_SIZE  20.0f  // float; Directional arrow height
#define GRAPH_SPEED 15     // int;   Speed to make graph settle
#define NODE_PUSH   1.1f   // float; Each nodes repulsion force
#define EULER_WAIT  1.0f   // float; Start wait time in seconds before next arc in euler tour 
#define BUTTON_SIZE 35.0f  // float; Size of the path control buttons


// Do not touch.

typedef enum { NEXT, PREVIOUS, PAUSE, NODE, INCR, DECR, PATH, RESET, REVERSE, NOTHING } buttonState;

typedef struct nodepos {

    Vector2 coords;
    Vector2 velocity;
    
} NodePos;

void run_visualization(Graph *graph, unsigned short *path, int pathLength);
int findArc(Graph *graph, unsigned short nodeFromID, unsigned short nodeToID);
void step_graph_frame(Graph *graph, NodePos *nodesData, float deltatime);
void drawCurvedLine(Vector2 nodeFromXY, Vector2 nodeToXY, Color color);
void drawEulerTourStep(NodePos *nodesData, unsigned short nodeFromID, unsigned short nodeToID);