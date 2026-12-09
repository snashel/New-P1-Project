
#pragma once

#include "functions.h"
#include "raylib.h"
#include "raymath.h"


// Configs for visualization
#define SCREEN_WIDTH  1200  // int;   Pixels the tall way
#define SCREEN_HEIGHT 900  // int;   Pixels the long way

#define NUMBER_SIZE 30.0f  // float;   Node number size 
#define NODE_RADIUS 30.0f  // float; Node radius
#define ARC_EXTEND  4.0f   // float; Arc length graph multiplier
#define LINE_THICK  3.0f   // float; Line thickness 
#define ARROW_SIZE  20.0f  // float; Directional arrow height
#define GRAPH_SPEED 20.0f  // float;   Speed to make graph settle
#define NODE_PUSH   1.2f   // float; Each nodes repulsion force
#define BUTTON_SIZE 35.0f  // float; Size of the path control buttons
#define INFO_SIZE   30.0f  // float;   Size of information text size

// Start index of Euler tour traversal speed and array of speeds (wl)
// Speed is seconds wait between enumerating the Euler path visualization
#define WT_START 4 //                                       v
inline constexpr float WaitLevels[] = { 2.0f, 1.5f, 1.25f, 1.0f, 0.75f, 0.5f, 0.25f, 0.10f, 0.05f, 0.01f, 0.005f, 0.001f, 0.0001f };


// Do not touch.
 
#define WT_SIZE sizeof(WaitLevels) / sizeof(float)

typedef enum : unsigned char {

    NOTHING,
    DRAG_NODE,
    NEXT_ARC,
    PREVIOUS_ARC,
    PAUSE_PATH,
    TOGGLE_PATH,
    REVERSE_PATH,
    RESET_PATH,
    INCREMENT_SPEED,
    DECREMENT_SPEED,
    ZOOM_IN,
    ZOOM_OUT
    
} buttonState;

// trying a more array and index based approach because yes.

typedef struct visualState {

    Graph *graph;                      // Pointer to visualized graph
    unsigned short *et;                // Pointer to Euler tour (et)
    unsigned char *etTimesVisited;     // Times an arc has been visited by Euler tour
    float *n_x, *n_y;                  // Pointer to coordinates of nodes
    float *n_vx, *n_vy;                // Pointer to velocities of nodes
    Vector2 mousePoint;                // Coordinates of the mouse point
    unsigned int etCleared = 0;        // Number of arcs cleared at least once by Euler tour
    float zoomLevel = 1.0f;            // Zoom level of the visualization
    unsigned short n_Dragged = 0;      // Index to currently grabbed node
    unsigned short etSize = 1;         // Size of Euler tour array
    unsigned short etIndex = 0;        // Index of current path
    unsigned short etFrom = 0;         // Index to currently shown from node
    unsigned short etTo = 0;           // Index to currently shown to node
    bool etPause = true;               // Euler tour paused or not
    bool etShow = true;                // Euler tour showing or not
    bool etReverse = false;            // Euler tour reversed or not
    unsigned char wlIndex = WT_START;  // Index of current speed of Euler tour
    unsigned char wlSize = WT_SIZE;    // Size of wait level array
    buttonState buttonState = NOTHING; // Currently clicked button
    
} VisualState;

void run_visualization(VisualState *state);
VisualState init_state(Graph *graph);
