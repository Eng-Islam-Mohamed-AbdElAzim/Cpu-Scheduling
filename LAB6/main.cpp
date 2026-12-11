#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include "Ziad.h"
using namespace std;

int main() {
    string mode;
    cin >> mode;                 // "trace" or "stats"

    string policyLine;
    cin >> policyLine;           // example: 1,2-4,3

    int lastInstant;
    cin >> lastInstant;

    int n;
    cin >> n;

    vector<Process> processes;
    for (int i = 0; i < n; i++) {
        string line;
        cin >> line;             // example: A,0,3

        Process proc;
        proc.name = line[0];
        proc.finish = -1;
        proc.order = i;

        stringstream ss(line);
        string part;
        getline(ss, part, ',');          // name
        getline(ss, part, ',');
        proc.arrival = stoi(part);
        getline(ss, part, ',');
        proc.service = stoi(part);
        proc.remaining = proc.service;

        processes.push_back(proc);
    }

    vector<Policy> policies = readPolicies(policyLine);
    bool showTrace = (mode == "trace");

    for (int i = 0; i < (int)policies.size(); i++) {
        if (policies[i].id == 1) {
            FCFS(processes, lastInstant, showTrace);
        } else {
            cout << policyName(policies[i]) << "\n(not written yet)\n\n";
        }
    }

    return 0;
}
