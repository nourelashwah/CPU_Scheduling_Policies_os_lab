#include <iostream>
#include <sstream>
#include <string>
#include "input.h"

using namespace std;

InputData readInput() {
    InputData data;
    string line;
    getline(cin, data.mode);
    getline(cin, data.policyLine);
    getline(cin, line);
    data.lastInstant = stoi(line);
    getline(cin, line);
    int n = stoi(line);
    bool aging = false;
    stringstream policyStream(data.policyLine);
    string policy;

    while (getline(policyStream, policy, ',')) {
        stringstream policyParts(policy);
        string policyID;
        getline(policyParts, policyID, '-');
        if (stoi(policyID) == 8) {
            aging = true;
            break;
        }
    }
    //process info
    for (int i = 0; i < n; i++) {
        getline(cin, line);
        stringstream ss(line);
        Process p;
        char comma;
        int value;
        ss >> p.name >> comma >> p.arrival >> comma >> value;
        if (aging) {
            p.priority = value;
            p.serviceTime = 0;
        }
        else {
            p.serviceTime = value;
            p.priority = 0;
        }
        data.processes.push_back(p);
    }
    return data;
}