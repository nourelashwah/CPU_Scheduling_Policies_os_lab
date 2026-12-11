#ifndef OUTPUT_H
#define OUTPUT_H

#include <string>
#include <vector>
#include "process.h"

using namespace std;


void printTrace(const string& policyName, const vector<Process>& processes,
                const SimulationResult& result, int lastInstant);


void printStats(const string& policyName, const vector<Process>& processes,
                const SimulationResult& result);

#endif