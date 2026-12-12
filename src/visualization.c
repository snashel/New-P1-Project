
#include "visualization.h"
#include "functions.h"
#include "eulerTour.h"
#include <raylib.h>


static void step_graph_frame(VisualState state, float deltaTime);
static float calculate_velocities(VisualState state);
static void step_tour(VisualState *state);
static unsigned int find_arc(VisualState state);
static void process_click_release(VisualState *state, float *totalVelocity);
static void process_click_press(VisualState *state);
static void draw_arcs(VisualState state);
static void draw_nodes(VisualState state);
static void draw_path(VisualState state);

// Initializing all the state
VisualState init_state(Graph *graph) {

    int amountOfNodes = graph->amountOfNodes;
    int amountOfArcs  = graph->amountOfArcs;

    float *x  = (float *)malloc(amountOfNodes * sizeof(float));
    float *y  = (float *)malloc(amountOfNodes * sizeof(float));
    float *vx = (float *)malloc(amountOfNodes * sizeof(float));
    float *vy = (float *)malloc(amountOfNodes * sizeof(float));

    unsigned short size = 1;
    Arc *arcs = graph->arcArray;
    for (unsigned short arc = 0; arc < amountOfArcs; arc++) size += arcs[arc].flow;

    unsigned short *tour   = (unsigned short *)malloc(size * sizeof(unsigned short));
    unsigned char *visited =  (unsigned char *)calloc(amountOfArcs, sizeof(unsigned char));

    if (!(x && y && vx && vy && tour && visited)){

        printf("Failed to initialize the visual state arrays.\n");
        exit(EXIT_FAILURE);
    }

    euler_tour(*graph, &tour);

    for (unsigned int node = 0; node < amountOfNodes; node++) {

        float randomCoord = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;

        x[node] = SCREEN_WIDTH  * 0.5f + randomCoord;
        y[node] = SCREEN_HEIGHT * 0.5f + randomCoord;
        vx[node] = 1.0f;
        vy[node] = 1.0f;
    }

    // Euler tour state
    EulerTour eulerTour;
    eulerTour.tour = tour;
    eulerTour.visited = visited;
    eulerTour.size = size;
    eulerTour.traveled = 0;
    eulerTour.cleared = 0;
    eulerTour.index = 0;
    eulerTour.pause = true;
    eulerTour.show = true;
    eulerTour.reverse = false;
    eulerTour.speed = START_SPEED;

    // Nodes
    Nodes nodes;
    nodes.x = x;
    nodes.y = y;
    nodes.vx = vx;
    nodes.vy = vy;

    // Visual state
    VisualState visualState;
    visualState.graph = graph;
    visualState.nodes = nodes;
    visualState.eulerTour = eulerTour;
    visualState.zoom = 1.0f;
    visualState.grabNode = 0;
    visualState.buttonState = NOTHING;

    return visualState;
}

void run_visualization(VisualState state) {

    srand(1);

    float timer = 0.0f;
    float totalVelocity = 1.0f;
    float deltaTime = 0.0f;

    float *x = state.nodes.x;
    float *y = state.nodes.y;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "P1 - Graph");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        EulerTour tour = state.eulerTour;

        deltaTime = GetFrameTime() > 0.05f ? 0.05f : GetFrameTime();
        timer += deltaTime;

        if (totalVelocity) step_graph_frame(state, deltaTime);

        if (totalVelocity && timer >= 1.0f) {

            timer -= 1.0f;
            totalVelocity = calculate_velocities(state);
        }

        if (tour.show && !tour.pause && timer >= SPEED[tour.speed]) {

            timer -= SPEED[tour.speed];

            step_tour(&state);
        }

        state.mousePoint = GetMousePosition();

        if (state.buttonState != NOTHING && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

            timer = 0.1f;

            process_click_release(&state, &totalVelocity);
        }

        else if (state.buttonState == DRAG_NODE) {

            x[state.grabNode] = state.mousePoint.x;
            y[state.grabNode] = state.mousePoint.y;

            totalVelocity = 1.0f;

            if (!tour.pause) tour.pause = true;
        }

        else if (state.buttonState == NOTHING && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {

            process_click_press(&state);
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        draw_arcs(state);

        draw_nodes(state);

        if (tour.index) draw_path(state);

        DrawText(TextFormat(" Total length:  %d", tour.traveled), 10, 10, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Arc length:   %d", tour.traveled != 0 ? state.graph->arcArray[find_arc(state)].length : 0), 10, 10 + INFO_SIZE, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Arcs visited: %d / %d", tour.index, tour.size - 1), 10, 10 + INFO_SIZE * 2, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Arcs cleared: %d / %d", tour.cleared, state.graph->amountOfArcs), 10, 10 + INFO_SIZE * 3, INFO_SIZE, BLACK);
        DrawText(TextFormat(" Zoom level:  %.2f", state.zoom), 10, 10 + INFO_SIZE * 4.0f, INFO_SIZE, BLACK);

        if (tour.pause) DrawText("PAUSED", SCREEN_WIDTH / 2 - 50, 10, INFO_SIZE, BLACK);

        DrawCircle(BOTTOM_CONTROLS.x, BOTTOM_CONTROLS.y, BUTTON_SIZE, tour.pause == true ? RED : GREEN);
        DrawTriangle(B_NEXT_T, B_NEXT_L, B_NEXT_R, BLACK);
        DrawTriangle(B_PREVIOUS_T, B_PREVIOUS_R, B_PREVIOUS_L, BLACK);
        DrawCircle(B_REVERSE.x, B_REVERSE.y, BUTTON_SIZE, tour.reverse == true ? RED : GREEN);
        DrawText("R", B_RESET.x - BUTTON_SIZE, B_RESET.y - BUTTON_SIZE, BUTTON_SIZE * 2.0f, BLACK);

        DrawCircle(SIDE_CONTROLS.x, SIDE_CONTROLS.y, BUTTON_SIZE, tour.show == true ? GREEN : RED);
        DrawText(TextFormat("%.3f s", SPEED[tour.speed]), SIDE_CONTROLS.x + (5.0f + BUTTON_SIZE), SIDE_CONTROLS.y - INFO_SIZE * 0.5f, INFO_SIZE, BLACK);
        DrawTriangle(B_INCREASE_T, B_INCREASE_L, B_INCREASE_R, BLACK);
        DrawTriangle(B_DECREASE_R, B_DECREASE_T, B_DECREASE_L, BLACK);

        DrawRectangle(B_ZOOM_OUT.x - BUTTON_SIZE, B_ZOOM_OUT.y - BUTTON_SIZE / 8.0f, BUTTON_SIZE * 2.0f, BUTTON_SIZE / 4.0f, BLACK);
        DrawRectangle(B_ZOOM_IN.x - BUTTON_SIZE, B_ZOOM_IN.y - BUTTON_SIZE / 8.0f, BUTTON_SIZE * 2.0f, BUTTON_SIZE / 4.0f, BLACK);
        DrawRectangle(B_ZOOM_IN.x - BUTTON_SIZE / 8.0f, B_ZOOM_IN.y - BUTTON_SIZE, BUTTON_SIZE / 4.0f, BUTTON_SIZE * 2.0f, BLACK);

        EndDrawing();
    }

    CloseWindow();
}

static void step_graph_frame(VisualState state, float deltaTime) {

    float gravity = 0.20f;
    float damping = 0.03f;
    float restSpeed = 0.2f;

    float zoom = state.zoom;

    float typicalRest = 0.0f;
    Arc *arcArray = state.graph->arcArray;
    int amountOfArcs = state.graph->amountOfArcs;
    int amountOfNodes = state.graph->amountOfNodes;

    for (int edge = 0; edge < amountOfArcs; edge++) {

        typicalRest += arcArray[edge].length * ARC_EXTEND * zoom;
    }

    typicalRest /= amountOfArcs;

    float nodeRepulsion = NODE_PUSH * zoom * typicalRest * typicalRest;

    float *x  = state.nodes.x;
    float *y  = state.nodes.y;
    float *vx = state.nodes.vx;
    float *vy = state.nodes.vy;

    for (int nodeFrom = 0; nodeFrom < amountOfNodes - 1; nodeFrom++) {
        
        for (int nodeTo = nodeFrom + 1; nodeTo < amountOfNodes; nodeTo++) {

            Vector2 coordsTo = {.x = x[nodeTo], .y = y[nodeTo]};
            Vector2 coordsFrom = {.x = x[nodeFrom], .y = y[nodeFrom]};

            Vector2 velocityTo = {.x = vx[nodeTo], .y = vy[nodeTo]};
            Vector2 velocityFrom = {.x = vx[nodeFrom], .y = vy[nodeFrom]};
            
            Vector2 difference = Vector2Subtract(coordsTo, coordsFrom);
            float distance = sqrtf(Vector2LengthSqr(difference) + 400.0f);

            float repulsionForce = (nodeRepulsion / (distance * distance)) * deltaTime;
            Vector2 changedVelocity = Vector2Scale(difference, repulsionForce);

            velocityFrom = Vector2Subtract(velocityFrom, changedVelocity);
            velocityTo = Vector2Add(velocityTo, changedVelocity);

            vx[nodeFrom] = velocityFrom.x;
            vy[nodeFrom] = velocityFrom.y;
            vx[nodeTo] = velocityTo.x;
            vy[nodeTo] = velocityTo.y;
        }
    }

    for (int arc = 0; arc < amountOfArcs; arc++) {

        unsigned short nodeFrom = arcArray[arc].nodeFrom->id;
        unsigned short nodeTo = arcArray[arc].nodeTo->id;

        Vector2 coordsFrom = {.x = x[nodeFrom], .y = y[nodeFrom]};
        Vector2 coordsTo = {.x = x[nodeTo], .y = y[nodeTo]};

        Vector2 difference = Vector2Subtract(coordsTo, coordsFrom);
        float distance = Vector2Length(difference) + 0.0001f;

        float stretch = distance - arcArray[arc].length * ARC_EXTEND * zoom;
        float pullForce = NODE_PUSH * zoom * stretch;

        Vector2 changedVelocity = Vector2Scale(difference, (pullForce / distance) * deltaTime);
        
        Vector2 velocityFrom = {.x = vx[nodeFrom], .y = vy[nodeFrom]};
        Vector2 velocityTo = {.x = vx[nodeTo], .y = vy[nodeTo]};

        velocityFrom = Vector2Add(velocityFrom, changedVelocity);
        velocityTo = Vector2Subtract(velocityTo, changedVelocity);

        vx[nodeFrom] = velocityFrom.x;
        vy[nodeFrom] = velocityFrom.y;
        vx[nodeTo] = velocityTo.x;
        vy[nodeTo] = velocityTo.y;
    }

    Vector2 screenCenter = { SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f };
    float slowdown = powf(damping, deltaTime);
    float restspeedSquared = restSpeed * restSpeed;

    for (int node = 0; node < amountOfNodes; node++) {

        Vector2 coords = {.x = x[node], .y = y[node]};
        Vector2 velocity = {.x = vx[node], .y = vy[node]};

        Vector2 screenCenterDirection = Vector2Subtract(screenCenter, coords);
        
        velocity = Vector2Add(velocity, Vector2Scale(screenCenterDirection, gravity * deltaTime));

        velocity = Vector2Scale(velocity, slowdown);
        vx[node] = velocity.x;
        vy[node] = velocity.y;

        if (Vector2LengthSqr(velocity) < restspeedSquared) {

            vx[node] = 0;
            vy[node] = 0;
        }

        coords = Vector2Add(coords, Vector2Scale(velocity, deltaTime));

        x[node] = coords.x;
        y[node] = coords.y;
    }
}

static float calculate_velocities(VisualState state) {

    float totalVelocity = 0.0f;

    int amountOfNodes = state.graph->amountOfNodes;
    float *vx = state.nodes.vx;
    float *vy = state.nodes.vy;

    for (unsigned int node = 0; node < amountOfNodes; node++) {

        totalVelocity += fabs(vx[node]);
        totalVelocity += fabs(vy[node]);
    }

    return totalVelocity;
}

static void step_tour(VisualState *state) {

    EulerTour *tour = &state->eulerTour;

    if (!tour->reverse && tour->index < tour->size - 1) {

        tour->index++;
        unsigned int arc = find_arc(*state);

        tour->traveled += state->graph->arcArray[arc].length;

        if (!tour->visited[arc]) tour->cleared++;

        tour->visited[arc]++;
    }

    else if (tour->reverse && tour->index > 0) {

        int arc = find_arc(*state);
        tour->index--;

        tour->traveled -= state->graph->arcArray[arc].length;

        tour->visited[arc]--;

        if (!tour->visited[arc]) tour->cleared--;
    }
}

static unsigned int find_arc(VisualState state) {

    unsigned int arcIndex;

    unsigned int nodeFrom = state.eulerTour.tour[state.eulerTour.index - 1];
    unsigned int nodeTo   = state.eulerTour.tour[state.eulerTour.index];

    unsigned short amountArcsOut = state.graph->nodeArray[nodeFrom].amountArcsOut;
    Arc **arcsOut = state.graph->nodeArray[nodeFrom].arcsOut;

    for (unsigned int arc = 0; arc < amountArcsOut; arc++) {

        if (arcsOut[arc]->nodeTo->id == nodeTo) {

            arcIndex = arcsOut[arc]->id;
            break;
        }
    }
    return arcIndex;
}

static void process_click_release(VisualState *state, float *totalVelocity) {

    ButtonState click = state->buttonState;
    Vector2 mousePoint = state->mousePoint;
    EulerTour *tour = &state->eulerTour;

    switch (click) {

        case NEXT_ARC:
            if (CheckCollisionPointTriangle(mousePoint, B_NEXT_L, B_NEXT_R, B_NEXT_T)
                && tour->index < tour->size - 1 && tour->show) {

                bool reverse = tour->reverse;
                tour->reverse = false;
                step_tour(state);
                tour->reverse = reverse;
            }
            break;

        case PREVIOUS_ARC:
            if (CheckCollisionPointTriangle(mousePoint, B_PREVIOUS_R, B_PREVIOUS_T, B_PREVIOUS_L)
                && tour->index > 0 && tour->show) {

                bool reverse = tour->reverse;
                tour->reverse = true;
                step_tour(state);
                tour->reverse = reverse;
            }
            break;

        case PAUSE_PATH:
            if (CheckCollisionPointCircle(mousePoint, BOTTOM_CONTROLS, BUTTON_SIZE) && tour->show) {

                click = NOTHING;
            }
            break;

        case INCREASE_SPEED:
            if (CheckCollisionPointTriangle(mousePoint, B_INCREASE_T, B_INCREASE_L, B_INCREASE_R)
                && tour->speed > 0) {

                tour->speed--;
            }
            break;

        case DECREASE_SPEED:
            if (CheckCollisionPointTriangle(mousePoint, B_DECREASE_R, B_DECREASE_T, B_DECREASE_L)
                && tour->speed < SPEED_SIZE - 1) {

                tour->speed++;
            }
            break;

        case TOGGLE_PATH:
            if (CheckCollisionPointCircle(mousePoint, SIDE_CONTROLS, BUTTON_SIZE)) {

                tour->show = !tour->show;
            }
            break;

        case RESET_PATH:
            if (CheckCollisionPointCircle(mousePoint, B_RESET, BUTTON_SIZE)) {

                tour->index = 0;
                tour->traveled = 0;
                tour->cleared = 0;

                unsigned int amountOfArcs = state->graph->amountOfArcs;
                unsigned char *visited = tour->visited;

                for (unsigned int arcs = 0; arcs < amountOfArcs; arcs++) visited[arcs] = 0;
            }
            break;

        case REVERSE_PATH:
            if (CheckCollisionPointCircle(mousePoint, B_REVERSE, BUTTON_SIZE)) {

                tour->reverse = !tour->reverse;
            }
            break;

        case ZOOM_IN:
            if (CheckCollisionPointCircle(mousePoint, B_ZOOM_IN, BUTTON_SIZE)
                && state->zoom < 10.0f) {

                state->zoom += 0.05f;
                *totalVelocity = 1.0f;
            }
            break;

        case ZOOM_OUT:
            if (CheckCollisionPointCircle(mousePoint, B_ZOOM_OUT, BUTTON_SIZE)
                && state->zoom > 0.1f) {

                state->zoom -= 0.05f;
                *totalVelocity = 1.0f;
            }
            break;

        case DRAG_NODE:
            break;


        case NOTHING:
            break;
    }

    tour->pause = (tour->pause && click == NOTHING) ? false : true;
    state->buttonState = NOTHING;

}

static void process_click_press(VisualState *state) {

    state->buttonState = NOTHING;
    Vector2 mousePoint = state->mousePoint;

    if      (CheckCollisionPointCircle(mousePoint, BOTTOM_CONTROLS, BUTTON_SIZE)) state->buttonState = PAUSE_PATH;
    else if (CheckCollisionPointCircle(mousePoint, SIDE_CONTROLS, BUTTON_SIZE)) state->buttonState = TOGGLE_PATH;
    else if (CheckCollisionPointCircle(mousePoint, B_RESET, BUTTON_SIZE)) state->buttonState = RESET_PATH;
    else if (CheckCollisionPointCircle(mousePoint, B_REVERSE, BUTTON_SIZE)) state->buttonState = REVERSE_PATH;
    else if (CheckCollisionPointCircle(mousePoint, B_ZOOM_IN, BUTTON_SIZE)) state->buttonState = ZOOM_IN;
    else if (CheckCollisionPointCircle(mousePoint, B_ZOOM_OUT, BUTTON_SIZE)) state->buttonState = ZOOM_OUT;
    else if (CheckCollisionPointTriangle(mousePoint, B_NEXT_L, B_NEXT_R, B_NEXT_T)) state->buttonState = NEXT_ARC;
    else if (CheckCollisionPointTriangle(mousePoint, B_PREVIOUS_R, B_PREVIOUS_T, B_PREVIOUS_L)) state->buttonState = PREVIOUS_ARC;
    else if (CheckCollisionPointTriangle(mousePoint, B_INCREASE_T, B_INCREASE_L, B_INCREASE_R)) state->buttonState = INCREASE_SPEED;
    else if (CheckCollisionPointTriangle(mousePoint, B_DECREASE_R, B_DECREASE_T, B_DECREASE_L)) state->buttonState = DECREASE_SPEED;
    else {

        int amountOfNodes = state->graph->amountOfNodes;
        float *x = state->nodes.x;
        float *y = state->nodes.y;
        float zoom = state->zoom;

        for (int node = 0; node < amountOfNodes; node++) {

            Vector2 coords = {.x = x[node], .y = y[node]};

            if (CheckCollisionPointCircle(mousePoint, coords, NODE_RADIUS * zoom)) {

                state->buttonState = DRAG_NODE;
                state->grabNode = node;
                return;
            }
        }
    }
}

static void draw_arc(Vector2 nodeFrom, Vector2 nodeTo, Color color, float zoom) {

    Vector2 difference = Vector2Subtract(nodeTo, nodeFrom);
    float distance = Vector2Length(difference) + 0.0001f;

    Vector2 middle = Vector2Lerp(nodeFrom, nodeTo, 0.5f);
    Vector2 direction = Vector2Scale(difference, 1.0f / distance);
    Vector2 perpendicular = { direction.y, -direction.x };

    float curveStrength = distance * 0.25f;
    Vector2 dragPoint = Vector2Add(middle, Vector2Scale(perpendicular, curveStrength));

    DrawSplineSegmentBezierQuadratic(nodeFrom, dragPoint, nodeTo, LINE_THICK * zoom, color);

    Vector2 lineMiddle = Vector2Lerp(middle, dragPoint, 0.5f);
    Vector2 arrowBottom = Vector2Subtract(lineMiddle, Vector2Scale(direction, ARROW_SIZE * zoom));
    Vector2 arrowLeft = Vector2Add(arrowBottom, Vector2Scale(perpendicular, ARROW_SIZE * 0.5f * zoom));
    Vector2 arrowRight = Vector2Subtract(arrowBottom, Vector2Scale(perpendicular, ARROW_SIZE * 0.5f * zoom));

    DrawTriangle(lineMiddle, arrowLeft, arrowRight, color);
}

static void draw_arcs(VisualState state) {

    int amountOfArcs = state.graph->amountOfArcs;
    Arc *arcArray = state.graph->arcArray;
    unsigned char *visited = state.eulerTour.visited;

    float *x = state.nodes.x;
    float *y = state.nodes.y;

    float zoom = state.zoom;
    bool show = state.eulerTour.show;

    for (unsigned int arc = 0; arc < amountOfArcs; arc++) {

        unsigned short nodeFromID = arcArray[arc].nodeFrom->id;
        unsigned short nodeToID = arcArray[arc].nodeTo->id;

        Vector2 nodeFrom = {.x = x[nodeFromID], .y = y[nodeFromID]};
        Vector2 nodeTo   = {.x = x[nodeToID],   .y = y[nodeToID]};

        draw_arc(nodeFrom, nodeTo, (show && visited[arc] > 0) ? GREEN : BLACK, zoom);
    }
}

static void draw_nodes(VisualState state) {

    int amountOfNodes = state.graph->amountOfNodes;
    float zoom = state.zoom;

    float *x = state.nodes.x;
    float *y = state.nodes.y;

    for (int node = 0; node < amountOfNodes; node++) {

        DrawCircle(x[node], y[node], NODE_RADIUS * zoom, BLUE);
        DrawText(TextFormat("%d", node), x[node] - NODE_RADIUS * zoom * 0.5f + 1, y[node] - NODE_RADIUS * zoom * 0.5f + 1, NUMBER_SIZE * zoom, BLACK);
    }
}

static void draw_path(VisualState state) {

    EulerTour tour = state.eulerTour;

    unsigned short nodeFromID = tour.tour[tour.index - 1];
    unsigned short nodeToID   = tour.tour[tour.index];

    Vector2 nodeFrom = {.x = state.nodes.x[nodeFromID], .y = state.nodes.y[nodeFromID]};
    Vector2 nodeTo   = {.x = state.nodes.x[nodeToID], .y = state.nodes.y[nodeToID]};

    float zoom = state.zoom;

    draw_arc(nodeFrom, nodeTo, GOLD, zoom);
    DrawCircle(nodeFrom.x, nodeFrom.y, NODE_RADIUS * zoom, RED );
    DrawCircle(nodeTo.x, nodeTo.y, NODE_RADIUS * zoom, GREEN);
    DrawText(TextFormat("%d", nodeFromID), nodeFrom.x - NODE_RADIUS * zoom * 0.5f + 1, nodeFrom.y - NODE_RADIUS * zoom * 0.5f + 1, NUMBER_SIZE * zoom, BLACK);
    DrawText(TextFormat("%d",  nodeToID), nodeTo.x - NODE_RADIUS * zoom * 0.5f + 1, nodeTo.y - NODE_RADIUS * zoom * 0.5f + 1, NUMBER_SIZE * zoom, BLACK);

}
