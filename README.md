# P1-Project
Link to the GitHub repository: https://github.com/snashel/New-P1-Project
## Routing of Winter Service Vehicles
### Procedural Generation of a Strongly Connected Digraph
Done using Tarjan's algorithm as a helper.
### Routing on Graph Using the Lin & Zhao algorithm and the Edmonds & Johnson algorithm
Using Dijkstra's shortest path algorithm.
### Producing an Eulerian Tour

## Setup Guide
Clone the project.\
Build it.\
Run main.exe.\
Write number of nodes and arcs.\
Profit.
#### Changing the Chance for a Return Arc (AKA one-way or two-way roads)
In the ```graphGen.c``` file, ```ROAD_CHANCE``` defines the chance for an arc to have a return arc from its destination, or the chance of a two-way road. It should be between 0 and 1, with 0 having no return arcs, and 1 having return arcs on all pairs of connected nodes.
### Visualisation
Our visualisation has not been discussed much in our report. In correspondence with our supervisor, we decided keep it seperate, but still include it in the code base, to be able to see our results visualised.\
To run the visualisation, go to the ```main.c``` file, and find the code snippet at the bottom,
```
    // Initialize the visualization structure and run it.
    // run_visualization(init_state(&ejGraph));  // Edmonds & Johnson visualization.
    // run_visualization(init_state(&lzGraph));  // Lin & Zhao visualization.
```
and un-comment which graph to visualise. Then, rebuild project, run it, and the visualisation will show.

## Build Guide
CLion method recommended.
### Using gcc (probably Linux-only):
Make sure [gcc](https://gcc.gnu.org/install/) and [raylib](https://www.raylib.com/index.html) is installed.\
Open terminal and cd into the source code directory ```/New-P1-Project/src/```.\
Run the command below.
```
gcc main.c dijkstra.c edmondsJohnson.c eulerTour.c functions.c graphGen.c linZhao.c visualization.c -lm -lraylib -o main
```
Now the program can be run.
```
./main
```
### Using CMake (probably Linux-only):
Make sure [CMake](https://cmake.org/download/) and [gcc](https://gcc.gnu.org/install/) (or another C compiler) is installed.\
Open terminal and cd into the project directory ```/New-P1-Project/```\
Generate the build folder.
```
cmake -S . -B build
```
Build the program.
```
cmake --build build
```
And now the program can be run.
```
./build/bin/main
```
### Using CLion:
Open in CLion.\
Run the main configuration.
#### Project members
- Henrik F.B. Jensen
- Jakob Haaning Andersen
- Aske Bangsø Larsen
- Frederik Østergård
- Nicolas Gersvang Szilagyi
- Gustav Klinge