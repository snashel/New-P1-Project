
#pragma once

#include "functions.h"
#include "eulerTour.h"
#include "raylib.h"
#include "raymath.h"


// Configs for visualization
#define SCREEN_WIDTH  1200  // int;   Pixels the tall way
#define SCREEN_HEIGHT 900   // int;   Pixels the long way

#define NUMBER_SIZE 30.0f  // float;  Node number size 
#define NODE_RADIUS 30.0f  // float;  Node radius
#define ARC_EXTEND  4.0f   // float;  Arc length graph multiplier
#define LINE_THICK  3.0f   // float;  Line thickness 
#define ARROW_SIZE  20.0f  // float;  Directional arrow height
#define GRAPH_SPEED 20.0f  // float;  Speed to make graph settle
#define NODE_PUSH   0.5f   // float;  Each nodes repulsion force
#define BUTTON_SIZE 35.0f  // float;  Size of the path control buttons
#define INFO_SIZE   30.0f  // float;  Size of information text size
#define ZOOM_DETAIL 0.20f  // float;  At what zoom does arrows and numbers vanish.

// Start index of Euler tour traversal speed and array of speeds (wl)
// Speed is seconds wait between enumerating the Euler path visualization
#define START_SPEED 4 //                                               v
static const float SPEED[] = { 2.0f, 1.5f, 1.25f, 1.0f, 0.75f, 0.5f, 0.25f, 0.10f, 0.05f, 0.01f, 0.005f, 0.001f, 0.0001f };

// Coordinates of the controls, center point of pause button at bottom and toggle button on side
// Bottom controls: Play/Pause, Next, Previous, Reset, Reverse
#define BOTTOM_CONTROLS (Vector2){ .x = GetScreenWidth() * 0.5f, .y = GetScreenHeight() - BUTTON_SIZE - 3.0F }
// Side controls: Toggle path, Increse/Decrease speed, Zoom in/out
#define SIDE_CONTROLS   (Vector2){ .x = 3.0f + BUTTON_SIZE,  .y = GetScreenHeight() * 0.5f }

// Do not touch.
 
#define SPEED_SIZE (sizeof(SPEED) / sizeof(SPEED[0]))
#define GRAPH_CENTER (Vector2){ 0.0f, 0.0f }
#define SCREEN_CENTER (Vector2){ GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f }

typedef enum : unsigned char {

    NOTHING,
    DRAG_NODE,
    NEXT_ARC,
    PREVIOUS_ARC,
    PAUSE_PATH,
    TOGGLE_PATH,
    REVERSE_PATH,
    RESET_PATH,
    FREEZE_PHYSICS,
    INCREASE_SPEED,
    DECREASE_SPEED,
    ZOOM_IN,
    ZOOM_OUT
    
} ButtonState;

// trying a more array and index based approach because yes.
 
typedef struct nodes {

    float *x, *y;   // Pointer to coordinates of nodes
    float *vx, *vy; // Pointer to velocities of nodes
    
} Nodes;

typedef struct eulerTour {

    unsigned short *tour;   // Pointer to Euler tour
    unsigned char *visited; // Times an arc has been visited by tour

    unsigned int traveled;  // Total length traveled by tour
    unsigned short cleared; // Number of arcs cleared at least once by tour
    unsigned short size;    // Size of tour array
    unsigned short index;   // Index of current path
    
    bool pause;             // Tour paused or not
    bool show;              // Tour showing or not
    bool reverse;           // Tour reversed or not
    
    unsigned char speed;    // Index of current speed of tour
    
} EulerTour;

typedef struct visualState {
    
    Camera2D cam;            // 2D camera view.
    
    Nodes nodes;             // Positions of the nodes
    EulerTour eulerTour;     // State of the Euler tour
    
    Graph *graph;            // Pointer to visualized graph
    
    float avgArcLen;         // Average arc length, used for holding connected nodes together
    
    unsigned short grabNode; // Index to currently grabbed node
    bool frozen;             // If physics are frozen or not
    ButtonState buttonState; // Currently clicked button
    
} VisualState;


VisualState init_state(Graph *graph);
void run_visualization(VisualState state);


// All positions of the buttons. im sorry, i feel there is probably a better way.

#define B_NEXT_T (Vector2){.x = BOTTOM_CONTROLS.x + (5.0f + BUTTON_SIZE * 3.0f), .y = BOTTOM_CONTROLS.y}
#define B_NEXT_R (Vector2){.x = BOTTOM_CONTROLS.x + (5.0f + BUTTON_SIZE), .y = BOTTOM_CONTROLS.y + BUTTON_SIZE}
#define B_NEXT_L (Vector2){.x = BOTTOM_CONTROLS.x + (5.0f + BUTTON_SIZE), .y = BOTTOM_CONTROLS.y - BUTTON_SIZE}

#define B_PREVIOUS_T (Vector2){.x = BOTTOM_CONTROLS.x - (5.0f + BUTTON_SIZE * 3.0f), .y = BOTTOM_CONTROLS.y}
#define B_PREVIOUS_R (Vector2){.x = BOTTOM_CONTROLS.x - (5.0f + BUTTON_SIZE), .y = BOTTOM_CONTROLS.y + BUTTON_SIZE}
#define B_PREVIOUS_L (Vector2){.x = BOTTOM_CONTROLS.x - (5.0f + BUTTON_SIZE), .y = BOTTOM_CONTROLS.y - BUTTON_SIZE}

#define B_REVERSE (Vector2){.x = BOTTOM_CONTROLS.x - (5.0f * 2 + BUTTON_SIZE * 4.0f), .y = BOTTOM_CONTROLS.y}

#define B_RESET   (Vector2){.x = BOTTOM_CONTROLS.x + (5.0f * 2 + BUTTON_SIZE * 4.0f), .y = BOTTOM_CONTROLS.y}

#define B_INCREASE_T (Vector2){.x = SIDE_CONTROLS.x, .y = SIDE_CONTROLS.y - (5.0f + BUTTON_SIZE * 3.0f)}
#define B_INCREASE_R (Vector2){.x = SIDE_CONTROLS.x + BUTTON_SIZE, .y = SIDE_CONTROLS.y - (5.0f + BUTTON_SIZE)}
#define B_INCREASE_L (Vector2){.x = SIDE_CONTROLS.x - BUTTON_SIZE, .y = SIDE_CONTROLS.y - (5.0f + BUTTON_SIZE)}

#define B_FREEZE_PHYSICS (Vector2){.x = SIDE_CONTROLS.x, .y = SIDE_CONTROLS.y - (5.0f * 2.0f + BUTTON_SIZE * 5.0f)}

#define B_DECREASE_T (Vector2){.x = SIDE_CONTROLS.x, .y = SIDE_CONTROLS.y + (5.0f + BUTTON_SIZE * 3.0f)}
#define B_DECREASE_R (Vector2){.x = SIDE_CONTROLS.x - BUTTON_SIZE, .y = SIDE_CONTROLS.y + (5.0f + BUTTON_SIZE)}
#define B_DECREASE_L (Vector2){.x = SIDE_CONTROLS.x + BUTTON_SIZE, .y = SIDE_CONTROLS.y + (5.0f + BUTTON_SIZE)}

#define B_ZOOM_IN  (Vector2){.x = SIDE_CONTROLS.x, .y = SIDE_CONTROLS.y + (5.0f * 2.0f + BUTTON_SIZE * 5.0f)}

#define B_ZOOM_OUT (Vector2){.x = SIDE_CONTROLS.x, .y = SIDE_CONTROLS.y + (5.0f * 3.0f + BUTTON_SIZE * 7.0f)}
