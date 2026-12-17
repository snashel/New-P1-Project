# P1-Project
## Routing of Winter Service Vehicles
### Procedural Generation of a Strongly Connected Digraph
Done using Tarjan's algorithm as a helper.
### Routing on Graph Using the Lin & Zhao algorithm and the Edmonds & Johnson algorithm
Using Dijkstra's shortest path algorithm.
### Producing an Eulerian Tour

## Setup Guide
Clone the project.
Build it.
Run main.exe.
Profit.
#### Modifying Node and Arc amount
In the ```main.c``` file, ```NODE_AMOUNT``` and ```EXTRA_ARC_AMOUNT``` can be easily modified. It is recommended to have ```EXTRA_ARC_AMOUNT``` set to 2-4 for a lower ```NODE_AMOUNT```, as this parameter is the amount of extra Arcs added to the whole generated graph.
#### Changing the Chance for a Return Arc (AKA one-way or two-way roads)
In the ```graphGen.c``` file, ```ROAD_CHANCE``` defines the chance for an arc to have a return arc from its destination, or the chance of a two-way road. It should be between 0 and 1, with 0 having no return arcs, and 1 having return arcs on all pairs of connected nodes.
### Visualisation
Our visualisation has not been discussed much in our report. In correspondence with our supervisor, we decided keep it seperate, but still include it in the code base, to be able to see our results visualised.
To run the visualisation, go to the ```main.c``` file, and find the code snippet,
```
    unsigned short *path = NULL;
    int pathLength = eulerTourPath(yaxGraph, &path);
    run_visualization(&yaxGraph, path, pathLength);
```
and make sure they are not commented out. Then, build and run ```main.exe``` and the visualisation will show.

#### Project members
- Henrik F.B. Jensen
- Jakob Haaning Andersen
- Aske Bangsø Larsen
- Frederik Østergård
- Nicolas Gersvang Szilagyi
- Gustav Klinge
