#pragma once

#include "functions.h"
#include <queue>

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
        printTrace("RR", p, row, lastInstant);
    else 
        printStats("RR", p);
}


void SRT(vector<Process> p, int lastInstant, bool showTrace) {



}



void Aging(vector<Process> p, int lastInstant, bool showTrace) {



}