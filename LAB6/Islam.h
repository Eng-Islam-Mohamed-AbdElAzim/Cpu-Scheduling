#pragma once
#include "functions.h"





void SPN(vector<Process> p, int lastInstant, bool showTrace){

    int n = p.size();
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;

    while (time < lastInstant){

        if (cpu == -1){

        int best = -1;

        for (int i = 0; i < n; i++){

            if (p[i].arrival <= time && p[i].remaining > 0){

                if (best == -1 || p[i].service < p[best].service || 
                    (p[i].service == p[best].service && p[i].order < p[best].order)){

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
    }
     if (showTrace) printTrace("SPN", p, row, lastInstant);
    else printStats("SPN", p);
}