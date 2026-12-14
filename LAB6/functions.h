#pragma once
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
using namespace std;



struct Process {
    char name;
    int arrival;
    int service;   
    int remaining;
    int finish;    
    int order;      
};


struct Policy {
    int id;
    int quantum;    
};


vector<Policy> readPolicies(string line) {
    vector<Policy> list;
    stringstream ss(line);
    string item;

    while (getline(ss, item, ',')) {
        Policy pol;
        pol.quantum = -1;

        int dash = item.find('-');
        if (dash == -1) {
            pol.id = stoi(item);
        } else {
            pol.id = stoi(item.substr(0, dash));
            pol.quantum = stoi(item.substr(dash + 1));
        }
        list.push_back(pol);
    }
    return list;
}

string policyName(Policy pol) {
    if (pol.id == 1) return "FCFS";
    if (pol.id == 2) return "RR-" + to_string(pol.quantum);
    if (pol.id == 3) return "SPN";
    if (pol.id == 4) return "SRT";
    if (pol.id == 5) return "HRRN";
    if (pol.id == 6) return "FB-1";
    if (pol.id == 7) return "FB-2i";
    if (pol.id == 8) return "Aging";
    return "Unknown";
}


void printTrace(string name, vector<Process> p, vector<string> row, int lastInstant) {
    cout << left << setw(6) << name;
    for (int t = 0; t <= lastInstant; t++) {
        cout << (t % 10) << " ";
    }
    cout << "\n";

    string line(6 + 2 * (lastInstant + 1), '-');
    cout << line << "\n";

    for (int i = 0; i < (int)p.size(); i++) {
        cout << left << setw(6) << string(1, p[i].name);
        for (int t = 0; t < lastInstant; t++) {
            cout << "|" << row[i][t];
        }
        cout << "| \n";
    }
    cout << line << "\n\n";
}


void printStats(string name, vector<Process> p) {
    int n = p.size();
    cout << name << "\n";

    cout << "Process    ";
    for (int i = 0; i < n; i++) printf("|  %c  ", p[i].name);
    printf("|\n");

    cout << "Arrival    ";
    for (int i = 0; i < n; i++) printf("|%3d  ", p[i].arrival);
    printf("|\n");

    cout << "Service    ";
    for (int i = 0; i < n; i++) printf("|%3d  ", p[i].service);
    printf("| Mean|\n");

    cout << "Finish     ";
    for (int i = 0; i < n; i++) printf("|%3d  ", p[i].finish);
    printf("|-----|\n");

    double sumTurn = 0;
    double sumNorm = 0;
    cout << "Turnaround ";
    for (int i = 0; i < n; i++) {
        int turn = p[i].finish - p[i].arrival;
        sumTurn += turn;
        sumNorm += (double)turn / p[i].service;
        printf("|%3d  ", turn);
    }
    printf("|%5.2f|\n", sumTurn / n);

    cout << "NormTurn   ";
    for (int i = 0; i < n; i++) {
        int turn = p[i].finish - p[i].arrival;
        printf("|%5.2f", (double)turn / p[i].service);
    }
    printf("|%5.2f|\n", sumNorm / n);
    cout << "\n";
}