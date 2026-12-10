
#ifndef PROCESS_H
#define PROCESS_H

#include <vector>
using namespace std;

struct Process {
    char name;
    int arrival;
    int serviceTime;
    int initialPriority;
};

struct ProcessState {
    int remainingTime;
    int currentPriority;
    int finishTime;
    bool finished;
};

struct SimulationResult {
    vector<int> runningAtTime;
    vector<int> finishTimes;
};

#endif
