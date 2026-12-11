#include <cstdio>
#include <string>
#include <vector>
#include "output.h"

using namespace std;

void printStats(const string& policyName, const vector<Process>& p, const SimulationResult& r) {
    int n = p.size();
    vector<int> turnaround(n);
    vector<double> norm(n);
    double sumTurn = 0, sumNorm = 0;

    // calculations
    for (int i = 0; i < n; i++) {
        turnaround[i] = r.finishTimes[i] - p[i].arrival;
        norm[i] = (double)turnaround[i] / p[i].serviceTime;
        sumTurn += turnaround[i];
        sumNorm += norm[i];
    }

    // printing (row labels are 11 characters, left-aligned)
    printf("%s\n", policyName.c_str());

    printf("Process    |");
    for (int i = 0; i < n; i++) printf("  %c  |", p[i].name);
    printf("\n");

    printf("Arrival    |");
    for (int i = 0; i < n; i++) printf("%3d  |", p[i].arrival);
    printf("\n");

    printf("Service    |");
    for (int i = 0; i < n; i++) printf("%3d  |", p[i].serviceTime);
    printf(" Mean|\n");

    printf("Finish     |");
    for (int i = 0; i < n; i++) printf("%3d  |", r.finishTimes[i]);
    printf("-----|\n");

    printf("Turnaround |");
    for (int i = 0; i < n; i++) printf("%3d  |", turnaround[i]);
    printf("%5.2f|\n", sumTurn / n);

    printf("NormTurn   |");
    for (int i = 0; i < n; i++) printf("%5.2f|", norm[i]);
    printf("%5.2f|\n", sumNorm / n);

    printf("\n");
}