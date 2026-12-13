#pragma once
#include "functions.h"
#include <queue>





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

void HRRN(vector<Process> p, int lastInstant, bool showTrace){
    int n = p.size();
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;
    vector<double> HRRN_var(n, 0);
    int time_waiting =0;

    while (time < lastInstant){

        if (cpu == -1){

        int best = -1;

        for (int i = 0; i < n; i++){

            if (p[i].arrival <= time && p[i].remaining > 0){

                time_waiting = time - p[i].arrival;
                HRRN_var[i] = (double)(time_waiting + p[i].service) / p[i].service;

                if (best == -1 || HRRN_var[i] > HRRN_var[best] || 
                    (HRRN_var[i] == HRRN_var[best] && p[i].order < p[best].order)){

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
     if (showTrace) printTrace("HRRN", p, row, lastInstant);
    else printStats("HRRN", p);
     
}

void FB1(vector<Process> p, int lastInstant, bool showTrace){

     int n = p.size();
    vector<queue<int>> queues(lastInstant + 1);
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;
    vector<int> level(n, 0);
    while (time < lastInstant){
        cpu = -1;
        for (int i = 0; i < n; i++){
            if (p[i].arrival == time  && p[i].remaining > 0){
                queues[0].push(i);
            }
        }
        for (int i = 0; i < queues.size(); i++){

            if (!queues[i].empty()){

                cpu = queues[i].front();
                queues[i].pop();
                level[cpu]=i;
                break;

            }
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
        else{
            level[cpu]++;
            queues[level[cpu]].push(cpu);
        }
    }
     if (showTrace) printTrace("FB1", p, row, lastInstant);
    else printStats("FB1", p);
        
    }
