#include "process.h"

// Empty result: the CPU is idle (-1) at every instant and no process has finished (-1).
SimulationResult makeResult(int n, int lastInstant) {
    SimulationResult r;
    r.runningAtTime.assign(lastInstant, -1);
    r.finishTimes.assign(n, -1);
    return r;
}

// One fresh ProcessState per process, so a policy never sees what an earlier policy changed.
vector<ProcessState> makeStates(const vector<Process>& p) {
    vector<ProcessState> s(p.size());
    for (size_t i = 0; i < p.size(); i++) {
        s[i].remainingTime   = p[i].serviceTime;
        s[i].currentPriority = p[i].initialPriority;
        s[i].finishTime      = -1;
        s[i].finished        = false;
    }
    return s;
}