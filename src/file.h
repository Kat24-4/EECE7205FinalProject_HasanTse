#pragma once

using namespace std; 

/**
 * loads course data from an inputted file and stores it in a list of course objects 
 * 
 * param - file: an open file stream generated from the file given by the user
 * 
 * return - a list of course objects created from the data in the file, or an empty list if the file data is invalid or the file is empty 
 */
vector<Course*> loadData(ifstream& file);


/**
 * generate a CSV file that matches the input and add the assigned time slot and room number 
 */
void writeFile(vector<Course*>& courses, string fileName);