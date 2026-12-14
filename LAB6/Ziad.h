#pragma once

#include "functions.h"
#include <queue>
#include <deque>

void FCFS(vector<Process> p, int lastInstant, bool showTrace) {
    int n = p.size();

    vector<string> row(n, string(lastInstant, ' '));

    int cpu = -1;
    int time = 0;

    while (time < lastInstant) {
        if (cpu == -1) {
            int best = -1;
            for (int i = 0; i < n; i++) {
                //no process arrived
                if (p[i].remaining <= 0 || p[i].arrival > time) continue;
                if (best == -1 || p[i].arrival < p[best].arrival ||
                    (p[i].arrival == p[best].arrival && p[i].order < p[best].order)) {
                    best = i;
                }
            }
            cpu = best;
        }

        //no process arrived
        if (cpu == -1) {
            time++;
            continue;
        }

        for (int i = 0; i < n; i++) {
            //no process arrived or process finished
            if (p[i].arrival > time || p[i].remaining <= 0) continue;
            //process is running
            if (i == cpu) row[i][time] = '*';
            //process is waiting
            else row[i][time] = '.';
        }

        //process is running
        p[cpu].remaining--;
        time++;

        //process finished
        if (p[cpu].remaining == 0) {
            p[cpu].finish = time;
            cpu = -1;
        }
    }
    //print trace or stats
    if (showTrace) printTrace("FCFS", p, row, lastInstant);
    else printStats("FCFS", p);
}



void RR(vector<Process> p, int lastInstant, bool showTrace, int quantum) {

    int n = p.size();

    vector<string> row(n, string(lastInstant, ' '));

    int cpu = -1;
    int time = 0;
    int CQuantum = quantum;
    
    queue<int> PROC;
    vector<bool> added(n, false);

    while (time < lastInstant) {
        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= time && p[i].remaining > 0) {
                PROC.push(i);
                added[i] = true;
            }
        }
        if (cpu == -1) {
            CQuantum = quantum;
 
            if (PROC.empty()) {
                time++;
                continue;
            }
            cpu = PROC.front();
            PROC.pop();
        }

        for (int i = 0; i < n; i++) {
            if (p[i].arrival > time || p[i].remaining <= 0) 
                continue;
            if (i == cpu) 
                row[i][time] = '*';
            else 
                row[i][time] = '.';
        }

        p[cpu].remaining--;
        CQuantum--;
        time++;


        if (CQuantum == 0 && p[cpu].remaining > 0) {
            //we inserted the new arrived to the queue
            for (int i = 0; i < n; i++) {
                if (!added[i] && p[i].arrival <= time && p[i].remaining > 0) {
                    PROC.push(i);
                    added[i] = true;
                }
            }

            PROC.push(cpu); 
            cpu = -1;
        }
        else if (p[cpu].remaining == 0) {
            p[cpu].finish = time;
            cpu = -1;
        }

    }
        if (showTrace)
            printTrace("RR-" + to_string(quantum), p, row, lastInstant);
        else
            printStats("RR-" + to_string(quantum), p);
}



void SRT(vector<Process> p, int lastInstant, bool showTrace) {

    int n = p.size();
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;

    while (time < lastInstant){

        if (cpu == -1){
        int best = -1;

        for (int i = 0; i < n; i++){

            if (p[i].arrival <= time && p[i].remaining > 0){

                if (best == -1 || p[i].remaining < p[best].remaining || 
                    (p[i].remaining == p[best].remaining && p[i].order < p[best].order)){

                    best = i;
                }
            }
        }

        cpu = best;
        }
        if (cpu == -1){
            time++;
            continue;
        }

        for (int i = 0; i < n; i++){

            if (p[i].arrival > time || p[i].remaining <= 0) 
            continue;

            if (i == cpu) 
            row[i][time] = '*';

            else 
            row[i][time] = '.';
        }

        p[cpu].remaining--;
        time++;

        if (p[cpu].remaining == 0){

            p[cpu].finish = time;
            cpu = -1;
        }


        for (int i = 0; i < n; i++){

            if (p[i].arrival <= time && p[i].remaining > 0){

                if (cpu == -1 || p[i].remaining < p[cpu].remaining || (p[i].remaining == p[cpu].remaining && p[i].order < p[cpu].order))
                {
                    cpu = i;
                }
            }
        }
    }

     if (showTrace) 
        printTrace("SRT", p, row, lastInstant);
    else 
        printStats("SRT", p);

}



void Aging(vector<Process> p, int lastInstant, bool showTrace, int quantum) {

    int n = p.size();

    vector<string> row(n, string(lastInstant, ' '));

    int cpu = -1;
    int time = 0;
    int CQuantum = quantum;

    vector<bool> added(n, false);
    vector<int> per(n, 0);
    vector<int> initialPer(n, 0);
    deque<int> ready;


    for (int i = 0; i < n; i++) {
        per[i] = p[i].service;
        initialPer[i] = per[i];
    }

    int best = -1;
    bool exist = false;

    while (time < lastInstant) {

        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= time) {
                ready.push_back(i);
                added[i] = true;
            }
        }

        if (!exist) {
            for (int i = 0; i < n; i++) {
                if (p[i].arrival <= time) {
                    exist = true;
                    best = i;
                }
            }

            if (!exist) {
                time++;
                continue;
            }
        }

        if (cpu != -1)
            per[cpu] = initialPer[cpu];


        for (int i : ready) {
            per[i]++;
        }

        if (cpu != -1) {
            ready.push_back(cpu);
        }
        best = -1;

        for (int i : ready) {
            if (best == -1 || per[i] > per[best]) {
                best = i;
            }
        }

        if (best == -1) {
            cpu = -1;
            time++;
            continue;
        }

        for (auto it = ready.begin(); it != ready.end(); ++it) {
            if (*it == best) {
                ready.erase(it);
                break;
            }
        }

        for (int i = 0; i < n; i++) {
            if (p[i].arrival > time)
                continue;

            if (i == best)
                row[i][time] = '*';
            else
                row[i][time] = '.';
        }

        cpu = best;
        time++;
    }

    if (showTrace)
        printTrace("Aging", p, row, lastInstant);
    else
        printStats("Aging", p);
}



        