#include <iostream>
#include <string>
#include "input.h"
#include "scheduling.h"
#include "output.h"

using namespace std;

int main() {

    InputData data = readInput();

    if (data.mode == "trace") {

        if (data.policyLine == "1") {

            SimulationResult result = FCFS(data.processes, data.lastInstant);

            printTrace("FCFS", data.processes, result, data.lastInstant);
        }

        else if (data.policyLine.find("2-") == 0) {

            int quantum = stoi(data.policyLine.substr(2));

            SimulationResult result = RR(data.processes, data.lastInstant, quantum);

            printTrace("RR-" + to_string(quantum), data.processes, result, data.lastInstant);
        }

        else if (data.policyLine == "4") {

            SimulationResult result = SRT(data.processes, data.lastInstant);

            printTrace("SRT", data.processes, result, data.lastInstant);
        }

        else if (data.policyLine == "6") {

            SimulationResult result = FB1(data.processes, data.lastInstant);

            printTrace("FB-1", data.processes, result, data.lastInstant);
        }
    }

    return 0;
}