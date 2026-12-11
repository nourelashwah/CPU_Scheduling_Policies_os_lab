#ifndef INPUT_H
#define INPUT_H

#include "process.h"
#include <vector>
#include <string>

using namespace std;

struct InputData {
    string mode;
    string policyLine;
    int lastInstant;
    vector<Process> processes;
};

InputData readInput();

#endif