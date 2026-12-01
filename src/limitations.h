#pragma once 

/**
 * A global variable representing the constraint of the number of time slots available 
 */
const int NUM_TIME_SLOTS = 12;

/**
 * A global varaible representing the constraint of the number of rooms available 
 */
const int TOTAL_ROOMS = 100; 

/**
 * A list of all of the possible available time slots of size NUM_TIME_SLOTS from "limitations.h"
 */
const vector<string> TIMES = {
    "8-8:50am", "9-9:50am", "10-10:50am", "11-11:50am",
    "12-12:50pm", "1-1:50pm", "2-2:50pm", "3-3:50pm",
    "4-4:50pm", "5-5:50pm", "6-6:50pm", "7-7:50pm",
};

/**
 * A list of all the possible available room numbers of size TOTAL_ROOMS from "limitations.h"
 */
const vector<int> ROOMS = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 
    11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 
    31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 
    51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 
    61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 
    71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 
    91, 92, 93, 94, 95, 96, 97, 98, 99, 100
};