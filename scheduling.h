#ifndef SCHEDULING_H
#define SCHEDULING_H

#include "process.h"
#include <vector>

using namespace std;

void FCFS(vector<Process> processes);
void RR(vector<Process> processes, int quantum);
void SPN(vector<Process> processes);
void SRT(vector<Process> processes);
void HRRN(vector<Process> processes);
void FB1(vector<Process> processes);
void FB2i(vector<Process> processes);
void Aging(vector<Process> processes, int quantum);

#endif