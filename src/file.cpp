#include <fstream> 
#include <iostream>
#include <sstream>

#include "course.h"
#include "file.h"

using namespace std; 

/**
 * loads course data from an inputted file and stores it in a list of course objects 
 * 
 * param - file: an open file stream generated from the file given by the user
 * 
 * return - a list of course objects created from the data in the file, or an empty list if the file data is invalid or the file is empty 
 */
vector<Course*> loadData(ifstream& file) {
    vector<Course*> courses; 
    string line;

    // go through each line of the file 
    while (getline(file, line)) {
        vector<string> fields;
        string item = "";
        bool inQuotes = false;

        // read each field on a line and account for a field that is wrapped in quotes (list of student names)
        for (size_t i = 0; i < line.length(); i++) {
            char ch = line[i];

            if (ch == '"') { // if in quotes note if it is a quote in a string or if it is the start or end of a quoted field
                if (inQuotes && i + 1 < line.length() && line[i+1] == '"') {
                    item += '"';
                    i++;
                } else {
                    inQuotes = !inQuotes;
                }
            } else if (ch == ',' && !inQuotes) { // when a comma is found, store the current field
                fields.push_back(item);
                item = "";
            } else { // otherwise continue gathering characters for the current field 
                item += ch;
            }
        }
        fields.push_back(item); // don't forget last item read

        // if there are more or less than 3 fields, the data file has the incorrect amount of information, state the error and return an empty list
        if (fields.size() != 3) { 
            cout << "Invalid Input File! Incorrect number of input fields." << endl; 
            return {}; 
        }

        // pull name of course and professor
        string name = fields[0];
        string prof = fields[1]; 

        // parse the string of student names and turn it into a list of each students name as a string
        vector<string> students; 
        stringstream ss(fields[2]);
        string stud; 
        while(getline(ss, stud, ',')) {
            stringstream trimmer; 
            trimmer << stud; 
            string cleaned;
            trimmer >> ws; 
            getline(trimmer, cleaned);

            students.push_back(cleaned);
        }

        // create a course from the information pulled from the line
        Course* newCourse = new Course(name, prof, students);
        courses.push_back(newCourse);
    }

    // if courses are empty, state error
    if (courses.empty()) {
        cout << "File is empty!" << endl;
    }

    return courses; 
}


/**
 * generate a CSV file that matches the input and add the assigned time slot and room number 
 * 
 * param - courses: the list of courses created from the original input with the time slots and room numbers added
 * param - fileName: the name of the file to be created as a string
 */
void writeFile(vector<Course*>& courses, string fileName) {
    // open a file stream and exit if there is an error opening the new file
    ofstream saveFile(fileName);
     if (!saveFile.is_open()) {
            cout << "Could Not Open File." << endl;
            return;
    }

    // add each course to the file
    for (const Course* c : courses) {
        saveFile << c->name << "," << c->professor << ",\"";

        // format the list of students to match the original input format 
        for (size_t i = 0; i < c->students.size(); i++) {
            saveFile << c->students[i];

            if (i != c->students.size() - 1) {
                saveFile << ", ";
            }
        }

        saveFile << "\"," << c->time << "," << c->room << "\n";
    }

    saveFile.close();

    cout << "Your generated schedule can be found in the \"" << fileName << "\" file!" << endl; 
}