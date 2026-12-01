#pragma once 

#include <vector>

using namespace std;

/**
 * Data structure used to connect and assess the collection of input courses 
 * 
 * numV: the number of vertices/nodes in the graph 
 * adjList: a list that contains each vertex's adjacent verticies as lists (a list of lists)
 * lastCallCount: returns the most recent count for how many times BacktrackingUtil was run (used for algorithm experiment)
 */
class Graph {
    private: 
        int numV;
        vector<vector<int>> adjList; 

        /**
         * A recursive utility function for backtracking that assigns colors, 
         * checks if that color provides and valid solution (including max number of rooms and timelsots available), 
         * and undoes the work and retries if a valid solution is not present
         */
        bool BacktrackingUtil(vector<int>& results, int toColor, vector<int>& roomsTaken, long long& timesRun);

    public: 
        /**
         * Constructs a graph with v vertices by creating empty adjacency lists for each vertex and setting lastCallCount to 0
         */
        Graph(int v);

        /**
         * Adds an edge to the graph by adding each vertex to the others adjacency list
         */
        void AddEdge(int v1, int v2);

        /**
         * A greedy coloring algorithm that takes into account room and timeslot constraints and 
         * assigns each vertex the best color in that moment and continues on to the next without looking back
         */
        vector<int> GreedyColor();

        /**
         * A backtracking algorithm that colors the graph by checking if a solution is possible and undoing it if 
         * it does not provide a valid solution (calls BacktrackingUtil)
         */
        vector<int> BacktrackingColor();

        long long lastCallCount;
};