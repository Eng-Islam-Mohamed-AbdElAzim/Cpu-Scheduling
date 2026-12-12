#pragma once
#include "functions.h"

void FCFS(vector<Process> p, int lastInstant, bool showTrace) {
    int n = p.size();

    // One row per process. ' ' means not here, '*' running, '.' waiting.
    vector<string> row(n, string(lastInstant, ' '));

    int cpu = -1;   // index of the process on the CPU, -1 means idle
    int time = 0;

    while (time < lastInstant) {
        // CPU is free: pick the arrived process that has been waiting the longest.
        if (cpu == -1) {
            int best = -1;
            for (int i = 0; i < n; i++) {
                if (p[i].remaining <= 0 || p[i].arrival > time) continue;
                if (best == -1 || p[i].arrival < p[best].arrival ||
                    (p[i].arrival == p[best].arrival && p[i].order < p[best].order)) {
                    best = i;
                }
            }
            cpu = best;
        }

        // Nobody has arrived yet.
        if (cpu == -1) {
            time++;
            continue;
        }

        for (int i = 0; i < n; i++) {
            if (p[i].arrival > time || p[i].remaining <= 0) continue;
            if (i == cpu) row[i][time] = '*';
            else row[i][time] = '.';
        }

        p[cpu].remaining--;
        time++;

        if (p[cpu].remaining == 0) {
            p[cpu].finish = time;
            cpu = -1;
        }
    }

    if (showTrace) printTrace("FCFS", p, row, lastInstant);
    else printStats("FCFS", p);
}