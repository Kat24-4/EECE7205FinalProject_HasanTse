#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include "course.h"
#include "graph.h"
#include "file.h"
#include "util.h"
#include "experiment.h"

using namespace std;

int main() {
    // Menu to display run options available to user (test inputs, user input, or algorithm experiment)
    cout << "Welcome to Course and Exam Scheduler!" << endl; 
    cout << "Select a scenario to generate a schedule from: " << endl;
    cout << "\t1: Small Normal Input" << endl; 
    cout << "\t2: Boundary Input" << endl; 
    cout << "\t3: Invalid Input" << endl; 
    cout << "\t4: Empty Input" << endl; 
    cout << "\t5: Large Input" << endl;
    cout << "\t6: Failure Input" << endl; 
    cout << "\t7: Upload Your Own File" << endl; 
    cout << "\t8: Algorithm Comparison Experiement" << endl; 
    cout << "\t9: Exit" << endl; 

    int numCase; 
    string fileName;

    // switch case to determine what selection the user made and run the appropriate tasks to match
    while (fileName.empty()) {
        if (!(cin >> numCase)) {           
            cin.clear();                   
            cin.ignore(10000, '\n');       
            numCase = 0;                   
        }

        switch (numCase) {
            case 1: fileName = "data/normal.csv";       break;
            case 2: fileName = "data/boundary.csv";     break;
            case 3: fileName = "data/invalid.csv";      break;
            case 4: fileName = "data/empty.csv";        break;
            case 5: fileName = "data/large.csv";        break;
            case 6: fileName = "data/failure1000.csv"; break;
            case 7: {
                string temp; 
                cout << "Create a CSV file or ensure that your current CSV file's lines have the following structure -" << endl;
                cout << "\t[name of class,name of professor,\"list of student names seperated by comma\"]" << endl; 
                cout << "\tExample -> (BB101 Intro to Biology,John Doe,\"Jane Doe, Bob Doe, Alice Doe\")" << endl;
                cout << "Then, drag and drop your CSV file into the \"data\" folder of this project." << endl; 
                cout << "Press Enter when complete." << endl; 
                cin.clear();
                cin.ignore(10000, '\n');  
                cin.get();
                cout << "Enter the name of the file (include the .csv at the end, \"example.csv\"): "; 
                cin >> temp; 
                fileName = "data/" + temp; 
                break; 
            }
            case 8: return algoExperiment();
            case 9: cout << "Goodbye!" << endl; return 0; 
            default:
                cout << "Invalid Selection. Please Select (1-6): " << endl;
        }
    }

    // if algorithm experiement not selected, generate an output for the selected input file
    ifstream file(fileName);
    if (!file.is_open()) { // if file could not be opened, return an error
        cout << "Could Not Find or Open Input File." << endl;
        return 1;
    }

    // load data from file
    vector<Course*> courses = loadData(file);
    file.close();

    if (courses.empty()) { // report if data loading error occured 
        cout << "Error in Data Load. Exiting Program." << endl;
        return 1; 
    }

    // make and color the graph 
    Graph g = makeGraphFromCourses(courses);
    vector<int> colors = g.GreedyColor();

    if (colors.empty()) { // report if coloring error occured 
        cout << "Could not find a solution with the current number of rooms and time slots available." << endl; 
        return 1; 
    }

    // assign time slots and rooms and create output file 
    assignRoomsAndTimes(courses, colors);
    writeFile(courses, "schedule.csv");
    
    // delete courses to prevent memory leakage 
    for (Course* c : courses) {
        delete c;
    }
    courses.clear();

    return 0;
}