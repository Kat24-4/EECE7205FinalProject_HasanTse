#pragma once

#include "graph.h"
#include "course.h"

using namespace std; 

/**
 * creates a graph from the list of courses created from the data file, finds and adds all edges/connections between courses
 */
Graph makeGraphFromCourses(const vector<Course*>& courses);

/**
 * assign each course a room and a time based on the colors assigned to the graph made from the courses 
 */
void assignRoomsAndTimes(vector<Course*>& courses, vector<int> graphColors);