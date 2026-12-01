# EECE 7205 Final Project - Multi-Course and Exam Scheduler
Nashita Hasan, Katherine Tse

## Project Description 
### Problem Statement
- **Problem**: Courses and exams need to be scheduled so that there are not two in the same room and there are not students or professors with overlapping events.
- **Users**: The University Administration Team would use it for general course planning and professors would use it for exam scheduling.
- **Importance**: There are multiple cases and reasons why this problem is important. Scheduling conflicts affect students ability to learn fully. For example, if a student has an exam at the same time as a class, they are forced to either miss the class or the exam which compromises their learning. Professors also cannot teach and hold exams at the same time. They would have to pick between either teaching or being present to answer questions during exams. Additionally, two classes or exams cannot be held in the same space. This would create a suboptimal testing or classroom environment that would affect students' ability to learn and a professor's ability to teach. 
- **Relevance**: One single change can create a rippling effect of conflicts within a given schedule which can be time consuming if handled manually. Having an automated process, implemented in C++, will assist the administration and instructor staff in solving scheduling conflicts promptly.

### Proposed Solution
- **Main Features**:
  - Professor overlap checking (i.e. one professor cannot teach/hold an exam at the same time)
  - Student overlap checking (i.e. one student cannot attend two classes/exams at the same time)
  -  Room scheduling conflict checking (i.e. one room cannot hold two classes/exams at the same time)
- **Expected Inputs**: A datafile containing Information on exams and courses that include the professor and student list
- **Constraints**: the number of available rooms and the time slot range for scheduling. 
- **Expected Outputs**: All courses and exams with their assigned room and time displayed neatly. 

## Current Progress
### Iteration 1
- Team and topic selection

### Iteration 2
- Initial documentation (see [Final_Project_Proposal_HasanTse.pdf](https://github.com/Kat24-4/EECE7205FinalProject_HasanTse/blob/main/docs/Final_Project_Proposal_HasanTse.pdf) for further details)
  - Project title
  - Problem statement
  - Proposed solution
  - Team and individual objectives
  - Initial program design (main features, data structures, program flow, testing plan)
  - GitHub set-up and plan
  - Tools and Programming Language decisions

### Iteration 3
- Working Prototype (see [Final_Project_Iteration3_HasanTse.pdf](https://github.com/Kat24-4/EECE7205FinalProject_HasanTse/blob/main/docs/Final_Project_Iteration3_HasanTse.pdf) for further details)
  - load input data
  - greedy algorithm
  - build graph
  - assigning rooms and times
  - save output data
  - menu for running tests

### Iteration 4
- Complete Application and Algorithm Evaluation (see [Final_Project_Iteration4_HasanTse.pdf](https://github.com/Kat24-4/EECE7205FinalProject_HasanTse/blob/main/docs/Final_Project_Iteration4_HasanTse.pdf) for further details)
  - backtracking algorithm
  - instructions and capabilites for user uploaded data files
  - algorithm comparison and evaluation

## Program Limitations
At this time, we recognize the following limitations with our current implementation: 
- The program requires that professor and student names be typed exactly the same in order to find a match. This means that if there is an extra space between a first and a last name, or if capitalization is off, the program will not flag the overlap.
- The program does not optimize the time table. This means that the courses will be assigned to the earliest time possible which creates a morning heavy schedule.
- The program currently only runs with a CSV file input. Other file formats are not supported.
- Since the program uses the greedy algorithm there is a chance that the program can report not finding a solution when there is one.

## Build Instructions 
This project utilizes a makefile to build and generate an executable. Additional files generated during building are put into a separate build folder. 

### WSL/Linux and GCC/G++
To build the project, run the following command in the terminal while in main folder of the project: `make`

> **Note:** This project was built and tested on WSL Ubuntu using GCC/G++ to compile. Other C++ compilers have not been verified. 

## Run Instructions 
### WSL/Linux
To run the project, run the following command in the terminal after building and follow the prompts: `./scheduler`

> **Note:** This project was built and tested on WSL Ubuntu using a bash terminal. Other terminals have not been verified. 

## Cleaning Instructions 
### WSL/Linux
To remove all files in the project that were generated from building, run the following command in the terminal: `make clean`

## Sample datasets
Sample datasets can be found in the `/data` folder of the project. Small datasets were generted by hand. Large datasets were generated by Claude AI with the small datasets as reference.

> **Note:** All datasets are CSV file format and are structured as follows - 
>
> [name of course],[name of professor],[list of students ("Student 1, Student 2, Student 3")]

You can find the following datasets and scenarios: 
- `boundary.csv` : a small (3 course) example where all of the provided courses overlap
- `empty.csv` : an empty csv file to test error handling 
- `failure1000.csv` : a large example where greedy does not find a solution and backtracking functionally runs forever
- `invalid.csv` : a csv file with the incorrect number of feilds to check error handling 
- `large.csv` : a large (1000 course) example that a schedule can be generated from, also used in the algorithm comparison experiment  
- `normal.csv` : a small (3 course) example with two overlapping classes  
- `TestCase_50.csv` : a 50 course example used for the algorithm comparison experiment 
- `TestCase_500.csv` : a 500 course example used for the algorithm comparison experiment

All of these datasets can be tried by selecting the corresponding item through the menu that pops up when you first run the application. 

## Algorithm Experiment 
### The Algorithms 
#### Greedy Coloring 
Greedy algorithms work by selecting the best choice at that moment and continuing on
without looking back. In the context of our project, the algorithm assigns the first available color and continues on assuming that that color is correct. It never goes back to change or
update a color once it has been assigned.

##### Time and Space Complexity 
- $T(n) = O(V^2 + E)$
- Space Complexity = $O(V + E)$
- Auxiliary Space = $O(1)$

> **Note:** V represents the number of vertices in the graph, E represents the number of edges, and assuming an adjacency list is used to store the connections.

#### Graph Coloring with Backtracking
Backtracking algorithms work by building a solution one step at a time and abandoning a choice as soon as it leads to a dead end. In the context of this project, the algorithm assigns the first available time slot and room to an event and moves on to the next. If it reaches an event where none of the 12 time slots is valid, it goes back to the previous event, undoes that assignment, and tries the next available option.

##### Time and Space Complexity
- $T(n) = O(V + C^V)$
- Space Complexity = $O(V + E)$
- Auxiliary Space = $O(V)$

> **Note:** V represents the number of vertices in the graph, E represents the number of edges, C is the number of colors, and assuming an adjacency list is used to store the connections.

To see full details on both algorithmic approaches, see "Section 2: Algorithmic Approaches" of the [Final_Project_Iteration4_HasanTse.pdf](https://github.com/Kat24-4/EECE7205FinalProject_HasanTse/blob/main/docs/Final_Project_Iteration4_HasanTse.pdf) in the `/docs` folder.
### About the Experiment 
To test the differences between Greedy Coloring and Backtracking Coloring, execution time and memory consumption was measured for both algorithms on three different input sizes (50 courses, 500 courses, 1000 courses).

The C++ <chrono> library was used to measure the execution time of the program for each run. Overridden "new" and "delete" functions were used to gather the peak heap memory used, and a combination of tracking the number of recursive calls and the amount of stack memory reported by the g++ "-fstack-usage" flag was used to calculate the call stack memory usage. 

To see full details, see "Section 3: Experimental Evaluation" of the [Final_Project_Iteration4_HasanTse.pdf](https://github.com/Kat24-4/EECE7205FinalProject_HasanTse/blob/main/docs/Final_Project_Iteration4_HasanTse.pdf) in the `/docs` folder.

### Experiment Results 
The outputs of the experiment run can be found in the `/algoExperiment` folder of this project. This folder includes the schedules generated from both Greedy Coloring and Backtracking for all three input sizes, and the stack usage document ("final-graph.su") generated during compile time used to calculate the stack usage for each algorithm.  

#### Time Comparison Results 
##### Greedy Algorithm

| Input Size | Run 1 | Run 2 | Run 3 | Run 4 | Run 5 | Average |
|-----------:|------:|------:|------:|------:|------:|--------:|
| 50         | 15    | 14    | 13    | 13    | 14    | 13.8    |
| 500        | 187   | 160   | 157   | 133   | 129   | 153.2   |
| 1000       | 191   | 221   | 180   | 229   | 227   | 209.6   |

##### Backtracking Algorithm

| Input Size | Run 1 | Run 2 | Run 3 | Run 4 | Run 5 | Average |
|-----------:|------:|------:|------:|------:|------:|--------:|
| 50         | 17    | 18    | 16    | 20    | 10    | 16.2    |
| 500        | 241   | 115   | 110   | 125   | 114   | 141     |
| 1000       | 233   | 177   | 178   | 185   | 169   | 188.4   |

#### Memory Consumption Results 
##### Memory Usage (in bytes)
> **Note:** The formula for Backtracking Stack is  
> [Stack Size of Backtracking Color Function] + [Stack Size of Backtracking Util Function] × (Number of Times Backtracking Util is Called)

| Memory     | Greedy | Backtracking          |
|------------|-------:|----------------------:|
| Heap 50    | 256    | 248                   |
| Stack 50   | 336    | 144 + 144(51) = 7,488 |
| **Total 50** | **592** | **7,736**          |
| Heap 500   | 2,056  | 2,048                 |
| Stack 500  | 336    | 144 + 144(501) = 72,288 |
| **Total 500** | **2,392** | **74,336**      |
| Heap 1000  | 4,056  | 4,048                 |
| Stack 1000 | 336    | 144 + 144(1001) = 144,288 |
| **Total 1000** | **4,392** | **148,336**  |

##### Overall Memory Usage Graph
<img width="1054" height="1057" alt="MemGraph" src="https://github.com/user-attachments/assets/15dca761-d7b9-404e-8174-bb8dccd8b01f" />

#### Conclusion 
Backtracking ran slightly faster than Greedy, though the margin was negligible and did not fully match our complexity analysis, which predicted it would be slower. That slowdown only appeared in the 50-course case and the 1000-course case, where Backtracking failed to finish. Memory results matched our expectations: Greedy used far less because Backtracking's recursion grows the call stack significantly. Greedy is fast and memory efficient but guarantees neither a solution nor an optimal one, while Backtracking can better ensure a solution in smaller cases at the cost of time and memory. Since our implementations are not fully optimized, Backtracking times out on large inputs even when a solution exists, which limited how thoroughly we could test each algorithm. Based on our testing and results, this brings us to the conclusion that the Greedy algorithm is best suited for solving this problem.

### How to Recreate the Results
To run the Algorithm Experiment, follow the build and run instructions and select `8` once prompted to select from the menu. 

You should expect an output like this: 

<img width="690" height="892" alt="experimentSample" src="https://github.com/user-attachments/assets/8b0df2f2-42a5-4b1a-93fd-aef62596c8cc" />

## Example Execution
### Small Sample Execution
Input:

<img width="1358" height="168" alt="normal" src="https://github.com/user-attachments/assets/784219bb-c868-4149-b205-0a4f55f07de1" />

Run:

<img width="607" height="321" alt="normalSample" src="https://github.com/user-attachments/assets/214af6f0-b552-4862-96bc-7077d8146d83" />

Output:

<img width="1456" height="137" alt="normalOutput" src="https://github.com/user-attachments/assets/16091098-71aa-4627-8519-ac96e58bf8a8" />

### Large Sample Execution 
Input: see "large.csv" in the `data` folder for large input data 

Run:

<img width="618" height="316" alt="largeSample" src="https://github.com/user-attachments/assets/49460b3b-55e2-4eca-93a3-41f8c002f8c2" />


Output: see "largeOutput.csv" in the `data` for the output

## External Resource Acknowledgements
- Claude AI: Used to help debug and generate large sample datasets
- GeeksForGeeks: Used as resources on Greedy Coloring and Backtracking algorithms
  - Greedy Graph Coloring: [https://www.geeksforgeeks.org/dsa/graph-coloring-set-2-greedy-algorithm/](https://www.geeksforgeeks.org/dsa/graph-coloring-set-2-greedy-algorithm/)
  - Backtracking: [https://www.geeksforgeeks.org/dsa/graph-coloring-applications/](https://www.geeksforgeeks.org/dsa/graph-coloring-applications/) 
