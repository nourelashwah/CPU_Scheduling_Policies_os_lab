
#include <iostream>
#include <sstream>
#include <string>
#include "input.h"
#include "scheduling.h"
#include "output.h"

using namespace std;

int main()
{

    InputData data = readInput();

    bool trace = (data.mode.compare(0, 5, "trace") == 0);

    stringstream policies(data.policyLine);
    string token;

    while (getline(policies, token, ','))
    {

        // Split "id" or "id-q" into policy number and optional parameter
        size_t dash = token.find('-');

        int id = stoi(token.substr(0, dash));
        int q = (dash == string::npos) ? 1 : stoi(token.substr(dash + 1));

        SimulationResult result;
        string name;

        switch (id)
        {

        case 1:
            name = "FCFS";
            result = FCFS(data.processes, data.lastInstant);
            break;

        case 2:
            name = "RR-" + to_string(q);
            result = RR(data.processes, data.lastInstant, q);
            break;

        case 3:
            name = "SPN";
            result = SPN(data.processes, data.lastInstant);
            break;

        case 4:
            name = "SRT";
            result = SRT(data.processes, data.lastInstant);
            break;

        case 5:
            name = "HRRN";
            result = HRRN(data.processes, data.lastInstant);
            break;

        case 6:
            name = "FB-1";
            result = FB1(data.processes, data.lastInstant);
            break;

        case 7:
            name = "FB-2i";
            result = FB2i(data.processes, data.lastInstant);
            break;

        case 8:
            name = "Aging";
            result = Aging(data.processes, data.lastInstant, q);
            break;

        default:
            continue;
        }

        if (trace)
        {
            printTrace(name, data.processes, result, data.lastInstant);
        }
        else
        {
            printStats(name, data.processes, result);
        }
    }

    return 0;
}
