#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <cstdlib>

#include "course.h"
#include "graph.h"
#include "file.h"
#include "util.h"
#include "experiment.h"

using namespace std; 

MemTracker tracker;   // the single definition of the global tracker

/**
 * replacement for the global operator new that records every heap allocation in the tracker
 * 
 * param - size: the number of bytes the program requested
 * 
 * return - a pointer to the usable memory, which sits just past the hidden header 
 * 
 * throws bad_alloc if malloc fails 
 */
void* operator new(size_t size) {
    void* raw = malloc(size + sizeof(AllocHeader));
    if (!raw) throw bad_alloc();
    static_cast<AllocHeader*>(raw)->size = size; 
    tracker.curr_allo += size; 
    tracker.peak_allo = max(tracker.peak_allo, tracker.curr_allo);
    return static_cast<AllocHeader*>(raw) + 1; 
}

/**
 * replacement for the global operator delete that removes the freed bytes from the tracker
 * 
 * param - ptr: the pointer originally returned by operator new
 */
void operator delete(void* ptr) noexcept {
    if (!ptr) return;
    AllocHeader* h = static_cast<AllocHeader*>(ptr) - 1;
    tracker.curr_allo -= h->size; 
    free(h);
}

/**
 * sized version of delete that the compiler may call in some cases
 * 
 * param - ptr: the pointer originally returned by operator new
 * note - the size argument is ignored since the header already stores the size
 */
void operator delete(void* ptr, size_t) noexcept { operator delete(ptr); }

/** 
 * runs both the Greedy and Backtracking algorithms on multiple input sizes and reports the runtime, heap memory used, and the number of times the recusive function is run for each test
 * 
 * return - returns 0 if the experiement is run successfully, and 1 if an error occurs
 */
int algoExperiment() {
    cout << "==Welcome to the Algorithm Comparison Experiement==" << endl; 
    
    // 5o Course Experiment
    cout << "50 Courses: " << endl; 
    // opens file and returns an error if file cannot be open
    ifstream file50("data/TestCase_50.csv");
    if (!file50.is_open()) {
        cout << "Could Not Open Test Case 50 File." << endl;
        return 1;
    } 
    // creates two identical list of courses to be used for each algorithm
    vector<Course*> course50G = loadData(file50);
    file50.clear(); // needed to be able to reread the same file twice
    file50.seekg(0); // needed to be able to reread the same file twice
    vector<Course*> course50B = loadData(file50); 
    file50.close();

    // if either course list is empty, report an error in data loading 
    if (course50G.empty() || course50B.empty()) {
        cout << "Error in 50 Data Load. Exiting Program." << endl;
        return 1; 
    }

    // make two indentical graphs to use for eah algorithm
    Graph g50G = makeGraphFromCourses(course50G);
    Graph g50B = makeGraphFromCourses(course50B);

    tracker.reset(); // reset heap memory tracker to get accurate reading for the function
    auto start = chrono::steady_clock::now(); // start runtime clock 
    vector<int> colors50G = g50G.GreedyColor(); // run coloring algorithm 
    auto end = chrono::steady_clock::now(); // stop clock
    auto duration = chrono::duration_cast<chrono::microseconds>(end-start); // calculate heap memory used 
    // report findings 
    cout << "\tTime of Greedy 50 Courses: " << duration.count() << " us" << endl;
    cout << "\tPeak Heap Memory of Greedy 50 Courses: " << tracker.peakSinceReset() << " bytes" << endl;

    // if coloring worked, created output otherwise report an error 
    if (!colors50G.empty()) {
        assignRoomsAndTimes(course50G, colors50G);
        writeFile(course50G, "greedy50.csv");
    } else {
        cout << "Valid Solution Not Found Using Greedy on 50 Courses" << endl;
    }
    
    // run same set of steps as above for the next algorithm 
    tracker.reset();
    start = chrono::steady_clock::now();
    vector<int> colors50B = g50B.BacktrackingColor();
    end = chrono::steady_clock::now();
    duration = chrono::duration_cast<chrono::microseconds>(end-start);
    cout << "\tTime of Backtracking 50 Courses: " << duration.count() << " us" << endl;
    cout << "\tPeak Heap Memory of Backtracking 50 Courses: " << tracker.peakSinceReset() << " bytes" << endl;
    cout << "\tBacktracking Util Calls: " << g50B.lastCallCount << endl; 

    if (!colors50B.empty()) {
        assignRoomsAndTimes(course50B, colors50B);
        writeFile(course50B, "backtracking50.csv");
    } else {
        cout << "Valid Solution Not Found Using Backtracking on 50 Courses" << endl; 
    }

    // delete courses to prevent memeory leakage 
    for (auto* c: course50G) { delete c; }
    for (auto* c: course50B) { delete c; }
    course50G.clear();
    course50B.clear();

    // 500 Course Experiment
    cout << endl << "500 Courses: " << endl; 
    // run same experiement as above for larger input size
    ifstream file500("data/TestCase_500.csv");
    if (!file500.is_open()) {
        cout << "Could Not Open Test Case 500 File." << endl;
        return 1;
    } 
    vector<Course*> course500G = loadData(file500);
    file500.clear();
    file500.seekg(0);
    vector<Course*> course500B = loadData(file500); 
    file500.close();

    if (course500G.empty() || course500B.empty()) {
        cout << "Error in 500 Data Load. Exiting Program." << endl;
        return 1; 
    }

    Graph g500G = makeGraphFromCourses(course500G);
    Graph g500B = makeGraphFromCourses(course500B);

    tracker.reset();
    start = chrono::steady_clock::now();
    vector<int> colors500G = g500G.GreedyColor();
    end = chrono::steady_clock::now();
    duration = chrono::duration_cast<chrono::microseconds>(end-start);
    cout << "\tTime of Greedy 500 Courses: " << duration.count() << " us" << endl;
    cout << "\tPeak Heap Memory of Greedy 500 Courses: " << tracker.peakSinceReset() << " bytes" << endl;

    if (!colors500G.empty()) {
        assignRoomsAndTimes(course500G, colors500G);
        writeFile(course500G, "greedy500.csv");
    } else {
        cout << "Valid Solution Not Found Using Greedy on 500 Courses" << endl; 
    }

    tracker.reset();
    start = chrono::steady_clock::now();
    vector<int> colors500B = g500B.BacktrackingColor();
    end = chrono::steady_clock::now();
    duration = chrono::duration_cast<chrono::microseconds>(end-start);
    cout << "\tTime of Backtracking 500 Courses: " << duration.count() << " us" << endl;
    cout << "\tPeak Heap Memory of Backtracking 500 Courses: " << tracker.peakSinceReset() << " bytes" << endl;
    cout << "\tBacktracking Util Calls: " << g500B.lastCallCount << endl; 

    if (!colors500B.empty()) {
        assignRoomsAndTimes(course500B, colors500B);
        writeFile(course500B, "backtracking500.csv");
    } else {
        cout << "Valid Solution Not Found Using Backtracking on 500 Courses" << endl; 
    }

    for (auto* c: course500G) { delete c; }
    for (auto* c: course500B) { delete c; }
    course500G.clear();
    course500B.clear();

    // 1000 Course Experiement
    cout << endl << "1000 Courses: " << endl; 
    // run same experiement as above for larger input size
    ifstream file1000("data/large.csv");
    if (!file1000.is_open()) {
        cout << "Could Not Open Test Case 1000 File." << endl;
        return 1;
    }
    vector<Course*> course1000G = loadData(file1000);
    file1000.clear();
    file1000.seekg(0);        
    vector<Course*> course1000B = loadData(file1000);
    file1000.close();
    
    if ( course1000G.empty() || course1000B.empty()) {
        cout << "Error in 1000 Data Load. Exiting Program." << endl;
        return 1; 
    }

    Graph g1000G = makeGraphFromCourses(course1000G);
    Graph g1000B = makeGraphFromCourses(course1000B);

    tracker.reset();
    start = chrono::steady_clock::now();
    vector<int> colors1000G = g1000G.GreedyColor();
    end = chrono::steady_clock::now();
    duration = chrono::duration_cast<chrono::microseconds>(end-start);
    cout << "\tTime of Greedy 1000 Courses: " << duration.count() << " us" << endl;
    cout << "\tPeak Heap Memory of Greedy 1000 Courses: " << tracker.peakSinceReset() << " bytes" << endl;

    if (!colors1000G.empty()) {
        assignRoomsAndTimes(course1000G, colors1000G);
        writeFile(course1000G, "greedy1000.csv");
    } else {
        cout << "Valid Solution Not Found Using Greedy on 1000 Courses" << endl; 
    }

    tracker.reset();
    start = chrono::steady_clock::now();
    vector<int> colors1000B = g1000B.BacktrackingColor();
    end = chrono::steady_clock::now();
    duration = chrono::duration_cast<chrono::microseconds>(end-start);
    cout << "\tTime of Backtracking 1000 Courses: " << duration.count() << " us" << endl;
    cout << "\tPeak Heap Memory of Backtracking 1000 Courses: " << tracker.peakSinceReset() << " bytes" << endl;
    cout << "\tBacktracking Util Calls: " << g1000B.lastCallCount << endl; 

    if (!colors1000B.empty()) {
        assignRoomsAndTimes(course1000B, colors1000B);
        writeFile(course1000B, "backtracking1000.csv");
    } else {
        cout << "Valid Solution Not Found Using Backtracking on 1000 Courses" << endl; 
    }
    
    for (auto* c: course1000G) { delete c; }
    for (auto* c: course1000B) { delete c; }
    course1000G.clear();
    course1000B.clear();

    return 0; 
}