#pragma once

#include <cstddef>

using namespace std; 

/**
 * A strcture to help track the heap memory used by a function
 * 
 * curr_allo: the current amount of heap memory allocated 
 * peak_allo: the max amount of heap memeory allocated 
 * baseline: the starting value of memory allocated at the beginning of the function run
 */
struct MemTracker {
    size_t curr_allo = 0;
    size_t peak_allo = 0;
    size_t baseline = 0; 

    /**
     * resets the tracker to allow multiple functions to be tracked during one program run without encourntering underflow issues
     * 
     */
    void reset() {
        baseline = curr_allo; // makes the baseline the current allocation to allow the program to track only the memory assigned by the function itself
        peak_allo = curr_allo; // makes the peak allow eqaul to the baseline so comparisons stay accurate 
    }

    /**
     * calculates the amount of heap memeory used by a single function by subtracting the baseline from the peak allocation registered 
     * 
     * return - the amount of heap memeory used since a reset was called 
     */
    size_t peakSinceReset() const {return peak_allo - baseline;}
}; 

/**
 * the single global memory tracker, defined in experiment.cpp
 */
extern MemTracker tracker;

/**
 * A small header stored directly in front of every heap allocation so that delete knows
 * how many bytes to subtract from the tracker
 */
struct alignas(max_align_t) AllocHeader {size_t size;};

/**
 * replacement for the global operator new that records every heap allocation in the tracker
 */
void* operator new(size_t size);

/**
 * replacement for the global operator delete that removes the freed bytes from the tracker
 */
void operator delete(void* ptr) noexcept;
/**
 * sized version of delete that the compiler may call in some cases
 */
void operator delete(void* ptr, size_t) noexcept;

/** 
 * runs both the Greedy and Backtracking algorithms on multiple input sizes and reports the runtime, heap memory used, and the number of times the recusive function is run for each test
 * 
 * return - returns 0 if the experiement is run successfully, and 1 if an error occurs
 */
int algoExperiment();