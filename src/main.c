#include "functions.h"
#include "graphGen.h"
#include "edmondsJohnson.h"
#include "visualization.h"
#include "linZhao.h"
#include "eulerTour.h"

#define Arc mana
#define Rectangle mana2
#define CloseWindow kys
#define ShowCursor kys2
#include "external/glfw/src/internal.h"
#undef Arc
#undef Rectangle
#undef CloseWindow
#undef ShowCursor

#define NODE_AMOUNT 2000
#define EXTRA_ARC_AMOUNT 2

int main(void)
{
    // Generate graph for edmond johnson
    srand(SEED);
    Graph ejGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);
    printf("\n\nGraph generated with seed: %d\n", SEED);
    //printGraph(ejGraph);

    // Run Edmond Johnson
    // Calculate the time taken by edmonds


    LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
    LARGE_INTEGER Frequency;

    QueryPerformanceFrequency(&Frequency);
    QueryPerformanceCounter(&StartingTime);

    edmonds_johnson(ejGraph);

    QueryPerformanceCounter(&EndingTime);

    ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;
    ElapsedMicroseconds.QuadPart *= 1000000;
    ElapsedMicroseconds.QuadPart /= Frequency.QuadPart;
    printf("\n\nEdmond Johnson completed - time taken: %lf seconds\n", (double) ElapsedMicroseconds.QuadPart/1000000);
    //printGraph(ejGraph);

    // Generate graph for Yaxiong with a resat seed so it becomes identical
    srand(SEED);
    Graph yaxGraph = create_sc_digraph(NODE_AMOUNT, EXTRA_ARC_AMOUNT);

    // Run Yaxiong
    // Calculate the time taken by yax
    QueryPerformanceCounter(&StartingTime);

    lin_zhao(yaxGraph);

    QueryPerformanceCounter(&EndingTime);

    ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;
    ElapsedMicroseconds.QuadPart *= 1000000;
    ElapsedMicroseconds.QuadPart /= Frequency.QuadPart;
    printf("\n\nLin and Zhao completed - time taken: %lf seconds\n", (double) ElapsedMicroseconds.QuadPart/1000000);


    //printGraph(yaxGraph);

    //run_visualization(&ejGraph);

    //Perform the eulerian tour and print it
    //printEulerTour(ejGraph);
    //printEulerTour(yaxGraph);

    unsigned short *path = NULL;
    //int pathLength = eulerTourPath(yaxGraph, &path);
    //run_visualization(&yaxGraph, path, pathLength);

    return 0;
}

