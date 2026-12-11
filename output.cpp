#include <iostream>
#include <iomanip>
#include <string>
#include "output.h"

using namespace std;

void printTrace(const string& policyName,
                const vector<Process>& processes,
                const SimulationResult& result,
                int lastInstant) {

    int width = 6 + 2 * (lastInstant + 1);

    cout << left << setw(6) << policyName;

    for (int t = 0; t <= lastInstant; t++) {
        cout << t % 10 << " ";
    }

    cout << endl;

    for (int i = 0; i < width; i++) {
        cout << "-";
    }

    cout << endl;

    for (int i = 0; i < processes.size(); i++) {

        cout << processes[i].name << "     ";

        for (int t = 0; t < lastInstant; t++) {

            char symbol = ' ';

            if (result.runningAtTime[t] == i) {
                symbol = '*';
            }
            else if (processes[i].arrival <= t &&
                     (result.finishTimes[i] == -1 ||
                      t < result.finishTimes[i])) {
                symbol = '.';
            }

            cout << "|" << symbol;
        }

        cout << "| " << endl;
    }

    for (int i = 0; i < width; i++) {
        cout << "-";
    }

    cout << endl << endl;
}