//  * Time moves in unit steps; interval t means [t, t+1).
//  * Process (process.h) is the read-only input. Everything that changes while
//    a policy runs lives in a ProcessState, one per process, created fresh here.
//  * A policy fills SimulationResult:
//      runningAtTime[t] = index of the process on the CPU during [t, t+1),
//                         -1 if the CPU is idle
//      finishTimes[i]   = finish time of process i, -1 if it never finished
//    The trace printer derives '*' and '.' from these two vectors.
//  * Ties go to the process listed first in the input, unless stated otherwise.

#include <queue>
#include <vector>
#include "scheduling.h"

using namespace std;

// Ready = has arrived by time t and has not finished.
static bool isReady(const Process& p, const ProcessState& s, int t) {
    return p.arrival <= t && !s.finished;
}

// Give the CPU to process i starting at time t for at most `units` time units
// (stops early if it finishes or the simulation ends). Returns the new time.
static int runFor(SimulationResult& r, vector<ProcessState>& s, int i,
                  int t, int units, int lastInstant) {
    while (units > 0 && s[i].remainingTime > 0 && t < lastInstant) {
        r.runningAtTime[t] = i;
        s[i].remainingTime--;
        units--;
        t++;
    }
    if (s[i].remainingTime == 0 && !s[i].finished) {
        s[i].finished   = true;
        s[i].finishTime = t;
        r.finishTimes[i] = t;
    }
    return t;
}

// ---------------------------------------------------------------------------
// 3) SPN — Shortest Process Next (non-preemptive)
//    When the CPU is free, choose the ready process with the smallest service
//    time and run it to completion.
// ---------------------------------------------------------------------------
SimulationResult SPN(vector<Process> p, int lastInstant) {
    int n = p.size();
    SimulationResult r = makeResult(n, lastInstant);
    vector<ProcessState> s = makeStates(p);

    int t = 0;
    while (t < lastInstant) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (!isReady(p[i], s[i], t)) continue;
            if (best == -1 || p[i].serviceTime < p[best].serviceTime) best = i;
        }
        if (best == -1) { t++; continue; }                              // CPU idle
        t = runFor(r, s, best, t, s[best].remainingTime, lastInstant);   // to completion
    }
    return r;
}

// ---------------------------------------------------------------------------
// 5) HRRN — Highest Response Ratio Next (non-preemptive)
//    ratio = (waiting time + service time) / service time,
//    waiting time = t - arrival (it has not run yet: non-preemptive).
//    Choose the highest ratio and run it to completion.
// ---------------------------------------------------------------------------
SimulationResult HRRN(vector<Process> p, int lastInstant) {
    int n = p.size();
    SimulationResult r = makeResult(n, lastInstant);
    vector<ProcessState> s = makeStates(p);

    int t = 0;
    while (t < lastInstant) {
        int best = -1;
        double bestRatio = -1.0;
        for (int i = 0; i < n; i++) {
            if (!isReady(p[i], s[i], t)) continue;
            double waiting = t - p[i].arrival;
            double ratio = (waiting + p[i].serviceTime) / p[i].serviceTime;
            if (ratio > bestRatio) { bestRatio = ratio; best = i; }      // strict '>' keeps earlier on ties
        }
        if (best == -1) { t++; continue; }
        t = runFor(r, s, best, t, s[best].remainingTime, lastInstant);
    }
    return r;
}

// ---------------------------------------------------------------------------
// 7) FB-2i — Feedback queues, level i has quantum 2^i (1, 2, 4, 8, ...)
//    * New arrivals enter level 0 (highest priority).
//    * Always serve the lowest non-empty level; inside a level, the earlier
//      process in the input.
//    * A process runs up to its quantum without being preempted. If it is not
//      finished it moves one level down, UNLESS no other process is waiting,
//      in which case it keeps its level (nobody else needs the CPU).
//    * Processes arriving during a quantum are queued as they arrive, before
//      the running process is put back.
//    One min priority queue of (level, index) implements all the levels.
// ---------------------------------------------------------------------------
SimulationResult FB2i(vector<Process> p, int lastInstant) {
    int n = p.size();
    SimulationResult r = makeResult(n, lastInstant);
    vector<ProcessState> s = makeStates(p);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> ready;
    int next = 0;                                     // next process not yet arrived
    auto admitArrivals = [&](int now) {
        while (next < n && p[next].arrival <= now) ready.push({0, next++});
    };

    int t = 0;
    admitArrivals(t);
    while (t < lastInstant) {
        if (ready.empty()) { t++; admitArrivals(t); continue; }   // CPU idle

        int level = ready.top().first;
        int i     = ready.top().second;
        ready.pop();

        int quantum = 1 << level;                     // 2^level
        // one unit at a time so arrivals inside the quantum are admitted on time
        while (quantum > 0 && !s[i].finished && t < lastInstant) {
            t = runFor(r, s, i, t, 1, lastInstant);
            quantum--;
            admitArrivals(t);
        }

        if (!s[i].finished) {
            if (ready.empty()) ready.push({level, i});        // alone: keep level
            else               ready.push({level + 1, i});    // demote
        }
    }
    return r;
}

// ---------------------------------------------------------------------------
// 8) Aging (Xinu style), parameter = quantum q
//    Input's 3rd field is the initial priority (bigger = more important).
//    Processes have no service time, so they never finish.
//    At every scheduler call (every q time units):
//      1. current process: priority reset to its initial priority
//      2. every other eligible process (including one that just arrived): +1
//      3. run the highest-priority process for q units
//    Tie: the one that has waited more scheduler calls wins, then input order.
// ---------------------------------------------------------------------------
SimulationResult Aging(vector<Process> p, int lastInstant, int quantum) {
    int n = p.size();
    SimulationResult r = makeResult(n, lastInstant);
    vector<ProcessState> s = makeStates(p);

    vector<int> waitCalls(n, 0);   // scheduler calls since the process last ran
    vector<int> eligible;          // arrived processes (current + ready)
    int next = 0, current = -1;

    for (int t = 0; t < lastInstant; ) {
        while (next < n && p[next].arrival <= t) eligible.push_back(next++);
        if (eligible.empty()) { t++; continue; }              // CPU idle

        // steps 1 and 2
        for (int i : eligible) {
            if (i == current) { s[i].currentPriority = p[i].initialPriority; waitCalls[i] = 0; }
            else              { s[i].currentPriority++;                       waitCalls[i]++; }
        }
        // step 3: traverse the whole list for the best process
        int best = eligible[0];
        for (int i : eligible) {
            int pi = s[i].currentPriority, pb = s[best].currentPriority;
            if (pi > pb ||
               (pi == pb && waitCalls[i] > waitCalls[best]) ||
               (pi == pb && waitCalls[i] == waitCalls[best] && i < best))
                best = i;
        }
        current = best;

        for (int k = 0; k < quantum && t < lastInstant; k++, t++)
            r.runningAtTime[t] = current;
    }
    return r;   // finishTimes stay -1: Aging processes wait until the last instant
}