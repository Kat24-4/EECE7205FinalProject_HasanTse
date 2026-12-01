#pragma once 

#include <vector>
#include <string>

using namespace std;

/**
 * Stores relevant data for each individual course/exam
 * 
 * name: the name of the course/exam as a string
 * professor: the name of the professor assigned to the course/exam as a string
 * students: a list of all student names as strings
 * time: the time frame for the course/exam as a string 
 * room: the room number for the course as an integer
 */
class Course {
    public:
        string name;
        string professor;
        vector<string> students;
        string time;
        int room;

        /**
         * Constrcuts a Course with time and room unassigned
         * 
         * param - n: the name of the course/exam as a string
         * param - prof: the name of the professor as a string
         * param - studs: a list of all students as strings
         */
        Course(string n, string prof, vector<string> studs) {
            name = n;
            professor = prof;
            students = studs;
            time = "";
            room = 0; 
        }

        /**
         * Assigns time to existing course
         * 
         * param - t: the new time frame being assigned to the course as a string
         */
        void AssignTime(string t) {
            time = t; 
        }

        /**
         * Assigns the room number to existing course
         * 
         * param - r: the new room number being assigned to the course as a integer
         */
        void AssignRoom(int r) {
            room = r;
        }
};