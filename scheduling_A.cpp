#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include "scheduling.h"

using namespace std;


// FCFS
SimulationResult FCFS(vector<Process> processes, int lastInstant) {

    int n = processes.size();

    SimulationResult result = makeResult(n, lastInstant);

    vector<int> order;

    for (int i = 0; i < n; i++) {
        order.push_back(i);
    }

    stable_sort(order.begin(), order.end(),
        [&processes](int a, int b) {
            return processes[a].arrival < processes[b].arrival;
        });

    int currentTime = 0;

    for (int i = 0; i < n; i++) {

        int index = order[i];

        if (currentTime < processes[index].arrival) {
            currentTime = processes[index].arrival;
        }

        int startTime = currentTime;

        int finishTime = startTime + processes[index].serviceTime;

        result.finishTimes[index] = finishTime;

        for (int t = startTime; t < finishTime && t < lastInstant; t++) {
            result.runningAtTime[t] = index;
        }

        currentTime = finishTime;
    }

    return result;
}


// Round Robin
SimulationResult RR(vector<Process> processes, int lastInstant, int quantum) {

    int n = processes.size();

    SimulationResult result = makeResult(n, lastInstant);

    vector<int> remaining(n);

    for (int i = 0; i < n; i++) {
        remaining[i] = processes[i].serviceTime;
    }

    queue<int> ready;

    int current = -1;
    int quantumLeft = 0;
    int completed = 0;
    int t = 0;

    while (completed < n) {

        // Add newly arrived processes
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == t && remaining[i] > 0) {
                ready.push(i);
            }
        }

        // Check if current process finished
        if (current != -1 && remaining[current] == 0) {
            current = -1;
        }

        // Check quantum expiration
        if (current != -1 && quantumLeft == 0) {

            if (!ready.empty()) {
                ready.push(current);
                current = -1;
            }
            else {
                quantumLeft = quantum;
            }
        }

        // Select next process
        if (current == -1 && !ready.empty()) {
            current = ready.front();
            ready.pop();

            quantumLeft = quantum;
        }

        // Execute current process
        if (current != -1) {

            if (t < lastInstant) {
                result.runningAtTime[t] = current;
            }

            remaining[current]--;
            quantumLeft--;

            if (remaining[current] == 0) {
                result.finishTimes[current] = t + 1;
                completed++;
                current = -1;
            }
        }

        t++;
    }

    return result;
}
// Shortest Remaining Time
SimulationResult SRT(vector<Process> processes, int lastInstant) {

    int n = processes.size();

    SimulationResult result = makeResult(n, lastInstant);

    vector<int> remaining(n);

    for (int i = 0; i < n; i++) {
        remaining[i] = processes[i].serviceTime;
    }

    int completed = 0;
    int current = -1;
    int t = 0;

    while (completed < n) {

        // Check if current process has finished
        if (current != -1 && remaining[current] == 0) {
            current = -1;
        }

        // Select process with shortest remaining time
        int selected = current;

        for (int i = 0; i < n; i++) {

            if (processes[i].arrival <= t && remaining[i] > 0) {

                if (selected == -1 ||
                    remaining[i] < remaining[selected]) {

                    selected = i;
                }
            }
        }

        current = selected;

        // Execute selected process
        if (current != -1) {

            if (t < lastInstant) {
                result.runningAtTime[t] = current;
            }

            remaining[current]--;

            if (remaining[current] == 0) {
                result.finishTimes[current] = t + 1;
                completed++;
                current = -1;
            }
        }

        t++;
    }

    return result;
}
// Feedback Queue - FB-1
SimulationResult FB1(vector<Process> processes, int lastInstant) {

    int n = processes.size();

    SimulationResult result = makeResult(n, lastInstant);

    vector<int> remaining(n);

    for (int i = 0; i < n; i++) {
        remaining[i] = processes[i].serviceTime;
    }

    vector<queue<int>> queues(1);

    int completed = 0;
    int current = -1;
    int currentLevel = -1;
    int t = 0;

    while (completed < n) {
         for (int i = 0; i < n; i++) {

            if (processes[i].arrival == t && remaining[i] > 0) {
                queues[0].push(i);
            }
        }

        if (current != -1 && remaining[current] > 0) {

            bool someoneWaiting = false;

            for (int i = 0; i < queues.size(); i++) {
                if (!queues[i].empty()) {
                    someoneWaiting = true;
                    break;
                }
            }

            if (someoneWaiting) {

                currentLevel++;

                if (currentLevel >= queues.size()) {
                    queues.push_back(queue<int>());
                }

                queues[currentLevel].push(current);

                current = -1;
                currentLevel = -1;
            }
        }

        if (current == -1) {

            for (int i = 0; i < queues.size(); i++) {

                if (!queues[i].empty()) {

                    current = queues[i].front();
                    queues[i].pop();

                    currentLevel = i;

                    break;
                }
            }
        }
        if (current != -1) {

            if (t < lastInstant) {
                result.runningAtTime[t] = current;
            }

            remaining[current]--;

            if (remaining[current] == 0) {

                result.finishTimes[current] = t + 1;

                completed++;

                current = -1;
                currentLevel = -1;
            }
        }

        t++;
    }

    return result;
}