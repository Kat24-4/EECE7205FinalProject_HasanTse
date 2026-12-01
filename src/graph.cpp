#include <vector>
#include <algorithm>
#include <iostream>

#include "graph.h"
#include "limitations.h"

using namespace std;

/**
 * Constructs a graph with v vertices by creating empty adjacency lists for each vertex and setting lastCallCount to 0
 * 
 * param v: number of verticies in the graph 
 */
Graph::Graph(int v) : adjList(v) {
    numV = v;
    lastCallCount = 0;
}

/**
 * Adds an edge to the graph by adding each vertex to the others adjacency list
 * 
 * param - v1: the first vertex to be connected represented as an integer index in the adjList
 * param - v2: the second vertex to be connected represented as an integer index in the adjList
 */
void Graph::AddEdge(int v1, int v2) {
    adjList[v1].push_back(v2);
    adjList[v2].push_back(v1);   
}

/**
 * A greedy coloring algorithm that takes into account room and timeslot constraints and 
 * assigns each vertex the best color in that moment and continues on to the next without looking back
 * 
 * Time Complexity -> T(n) = (V^2 + E)
 * Space Complexity -> O(V + E)
 * Auxiliary Space -> O(1) 
 *  V -> number of vertices, E -> number of edges 
 * 
 * return - a list of integers representing the color of each vertex in the graph or an empty list of no solution is found
 */
vector<int> Graph::GreedyColor() {
    vector<int> results(numV);
    results[0] = 0; // colors the first vertex with the first color

    // sets all values in result to -1 to indicate a color has not been selected yet
    for (int i = 1; i < numV; i++) {
        results[i] = -1; 
    }

    vector<bool> availableColors(NUM_TIME_SLOTS); // list of booleans inidcating if a color is available for that current vertex
    vector<int> roomsTaken(NUM_TIME_SLOTS); // list of integers indicating the number of rooms that have already been assigned based on color assignment so far
    roomsTaken[0]++;

    // for loop to assign all vertices colors
    for (int j = 1; j < numV; j++) {
        // start with all colors being available
        fill(availableColors.begin(), availableColors.end(), true);

        // go through adjacency list and mark all colors that are unavaiable (colors already assigned to the vertex's neighbors)
        for (const auto& adj: adjList[j]) {
            if (results[adj] != -1) {
                availableColors[results[adj]] = false;
            }
        }

        int color; 
        for (color = 0; color < NUM_TIME_SLOTS; color++) {
            // if a color is available and still has rooms available, that is the color to assign
            if (availableColors[color] && roomsTaken[color] < TOTAL_ROOMS) {
                break; 
            }
        }

        // if the color assigned is outside of the time slot constraint, return an empty vector to indicate no solution found
        if (color == NUM_TIME_SLOTS) {
            return {};
        }

        results[j] = color; // assign color
        roomsTaken[color]++; // add that another room has been taken
    }

    return results; 
}

/**
 * A recursive utility function that assigns colors, 
 * checks if that color provides and valid solution (including max number of rooms and timelsots available),  
 * and undoes the work and retries if a valid solution is not present
 * 
 * param - results: a list storing the colors as integers assigned so far, passed by reference 
 * param - toColor: the index/integer value of the node that is actively being colored
 * param - roomsTaken: a list that stores how many courses have been assigned to each room so far 
 * param - timesRun: an integer value passed by reference to track how many times the function has been run (used for algorithm experiment)
 * 
 * return - true if the vertex can be colored and is part of a valid solution, false if not
 */
bool Graph::BacktrackingUtil(vector<int>& results, int toColor, vector<int>& roomsTaken, long long& timesRun) {
    // if index of vertex to color is same as number of vertices, all done
    if (toColor == numV) {
        return true;
    }

    // loop through all colors and check if it is part of a viable solution
    for (int color = 0; color < NUM_TIME_SLOTS; color++) {

        bool available = true; // start with it being available 

        // if color is assigned to an adjacent vertex, set to unavailable and move to next
        for (const auto& adj: adjList[toColor]) {
            if (results[adj] == color) {
                available = false; 
                break; 
            }
        }

        // if the color is available and the there are still available rooms try it as part of the solution
        if (available && roomsTaken[color] < TOTAL_ROOMS) { 
            results[toColor] = color; 
            roomsTaken[color]++;

            timesRun++; // track number of times BacktrackingUtil is called for Algorithm experiment
            
            // if all subsequent calls return true, the color is part of the valid solution so return true
            if(BacktrackingUtil(results, toColor + 1, roomsTaken, timesRun)) {
                return true; 
            }

            // otherwise, undo color choice and try a new one
            results[toColor] = -1; 
            roomsTaken[color]--;
        }
    }

    return false; 
}

/**
 * A backtracking algorithm that colors the graph by checking if a solution is possible and undoing it if 
 * it does not provide a valid solution (calls BacktrackingUtil)
 * 
 * Time Complexity -> T(n) = (V + C^V)
 * Space Complexity -> O(V + E)
 * Auxiliary Space -> O(V)
 *  V -> number of verticies, E -> number of edges, C -> number of colors 
 * 
 * return - a list of integers representing the color of each vertex in the graph or an empty list of no solution is found
 */
vector<int> Graph::BacktrackingColor() {
    vector<int> results(numV);

    // set all result values to -1 to indicate it has not been colored yet
    for (int i = 0; i < numV; i++) {
        results[i] = -1; 
    }

    vector<int> roomsTaken(NUM_TIME_SLOTS); // vector to track how many rooms are taken for each times slot/color
    long long timesRun = 1; // track how many times BacktrackingUtil is called

    // if BacktrackingUtil returns false, there is no valid solution so return an empty list
    if (BacktrackingUtil(results, 0, roomsTaken, timesRun) == false) {
        return {}; 
    }

    lastCallCount = timesRun; // store the number of times BacktrackingUtil is run

    return results; 
}