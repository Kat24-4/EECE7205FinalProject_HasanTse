#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <iostream>

#include "util.h"
#include "limitations.h"

/**
 * creates a graph from the list of courses created from the data file, finds and adds all edges/connections between courses
 * 
 * param - courses: a list of all the courses pulled from the data file
 * 
 * return - the graph generated from the courses with the number of vertices matching the number of courses and all edges representing overlapping courses
 */
Graph makeGraphFromCourses(const vector<Course*>& courses) {
    int numVertecies = courses.size();
    Graph eventGraph(numVertecies);

    // go through each course and compare its professor and students with all other courses later in the list 
    for(int i = 0; i < numVertecies - 1; i++) {
        for(int j = i + 1; j < numVertecies; j++) {
            if (courses[i]->professor == courses[j]->professor) { // if professor overlaps, add edge and move on (no need to check students, already overlapping)
                eventGraph.AddEdge(i, j);
            } else {
                // find which student list is longer and set that as the list to check against
                const vector<string>* check; 
                unordered_set<string> set; 
                if (courses[i]->students.size() > courses[j]->students.size()) {
                    check = &courses[i]->students;
                    set.insert(courses[j]->students.begin(), courses[j]->students.end());
                } else {
                    set.insert(courses[i]->students.begin(), courses[i]->students.end());
                    check = &courses[j]->students;
                }

                // check all items in the longer list against the shorter list, if a match is found, add an edge and move on (no need to keep checking)
                for (const auto& item: *check) {
                    if (set.count(item)) {
                        eventGraph.AddEdge(i, j);
                        break; 
                    }
                }
            }
        }
    }

    return eventGraph; 
}

/**
 * assign each course a room and a time based on the colors assigned to the graph made from the courses 
 * 
 * param - courses: the courses loaded from the input file that were used to make the graph 
 * param - graphColors: the colors assigned to each course via the graph coloring algorithm used 
 */
void assignRoomsAndTimes(vector<Course*>& courses, vector<int> graphColors) {
    vector<int> nextOpenRoom(NUM_TIME_SLOTS, 0);
    
    // if the number of courses does not match the number of colors, report an error in the graph coloring (not all vertecies were colored properly)
    if (courses.size() != graphColors.size()) {
        cout << "Error in Graph Coloring!" << endl;
        return; 
    }

    // go through every course and assign a time slot and a room
    for (size_t i = 0; i < courses.size(); i++) {
        int courseColor = graphColors[i];
        if (courseColor >= NUM_TIME_SLOTS) { // if the color assigned to the room is larger than the number of time slots, there is not a valid solution
            cout << "Not enough time slots for a conflict-free schedule!" << endl;
            return;
        }
        courses[i]->AssignTime(TIMES[courseColor]);

        if (nextOpenRoom[courseColor] >= TOTAL_ROOMS) { // if the number of rooms assigned to a color is already at the max number of rooms, there is not a valid solution
            cout << "Not enough rooms in slot " << TIMES[courseColor] << "!" << endl;
            return;
        }
        int room = ROOMS[nextOpenRoom[courseColor]]; 
        courses[i]->AssignRoom(room);
        nextOpenRoom[courseColor]++; // make sure to increment which room is next available at that time slot 
    }
}