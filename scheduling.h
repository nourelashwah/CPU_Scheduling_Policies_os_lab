#ifndef SCHEDULING_H
#define SCHEDULING_H

#include "process.h"
#include <vector>

using namespace std;

SimulationResult FCFS (vector<Process> processes, int lastInstant);
SimulationResult RR   (vector<Process> processes, int lastInstant, int quantum);
SimulationResult SPN  (vector<Process> processes, int lastInstant);
SimulationResult SRT  (vector<Process> processes, int lastInstant);
SimulationResult HRRN (vector<Process> processes, int lastInstant);
SimulationResult FB1  (vector<Process> processes, int lastInstant);
SimulationResult FB2i (vector<Process> processes, int lastInstant);
SimulationResult Aging(vector<Process> processes, int lastInstant, int quantum);

#endif