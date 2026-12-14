#pragma once
#include "functions.h"
#include <queue>
#include <cmath>

void SPN(vector<Process> p, int lastInstant, bool showTrace)
{

    int n = p.size();
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;

    while (time < lastInstant)
    {

        if (cpu == -1)
        {

            int best = -1;

            for (int i = 0; i < n; i++)
            {

                if (p[i].arrival <= time && p[i].remaining > 0)
                {

                    if (best == -1 || p[i].service < p[best].service ||
                        (p[i].service == p[best].service && p[i].order < p[best].order))
                    {

                        best = i;
                    }
                }
            }

            cpu = best;
        }
        if (cpu == -1)
        {
            time++;
            continue;
        }
        for (int i = 0; i < n; i++)
        {

            if (p[i].arrival > time || p[i].remaining <= 0)
                continue;

            if (i == cpu)
                row[i][time] = '*';

            else
                row[i][time] = '.';
        }

        p[cpu].remaining--;
        time++;

        if (p[cpu].remaining == 0)
        {

            p[cpu].finish = time;
            cpu = -1;
        }
    }
    if (showTrace)
        printTrace("SPN", p, row, lastInstant);
    else
        printStats("SPN", p);
}

void HRRN(vector<Process> p, int lastInstant, bool showTrace)
{
    int n = p.size();
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;
    vector<double> HRRN_var(n, 0);
    int time_waiting = 0;

    while (time < lastInstant)
    {

        if (cpu == -1)
        {

            int best = -1;

            for (int i = 0; i < n; i++)
            {

                if (p[i].arrival <= time && p[i].remaining > 0)
                {

                    time_waiting = time - p[i].arrival;
                    HRRN_var[i] = (double)(time_waiting + p[i].service) / p[i].service;

                    if (best == -1 || HRRN_var[i] > HRRN_var[best] ||
                        (HRRN_var[i] == HRRN_var[best] && p[i].order < p[best].order))
                    {

                        best = i;
                    }
                }
            }

            cpu = best;
        }
        if (cpu == -1)
        {
            time++;
            continue;
        }
        for (int i = 0; i < n; i++)
        {

            if (p[i].arrival > time || p[i].remaining <= 0)
                continue;

            if (i == cpu)
                row[i][time] = '*';

            else
                row[i][time] = '.';
        }

        p[cpu].remaining--;
        time++;

        if (p[cpu].remaining == 0)
        {

            p[cpu].finish = time;
            cpu = -1;
        }
    }
    if (showTrace)
        printTrace("HRRN", p, row, lastInstant);
    else
        printStats("HRRN", p);
}

void FB1(vector<Process> p, int lastInstant, bool showTrace)
{

    int n = p.size();
    vector<queue<int>> queues(lastInstant + 1);
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int last = -1;
    int time = 0;
    vector<int> level(n, 0);

    while (time < lastInstant)
    {
        cpu = -1;

        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival == time && p[i].remaining > 0)
            {
                queues[0].push(i);
            }
        }

        if (last != -1)
        {
            bool waiting = false;
            for (int i = 0; i < queues.size(); i++)
            {
                if (!queues[i].empty())
                {
                    waiting = true;
                    break;
                }
            }

            if (waiting)
                level[last]++;

            queues[level[last]].push(last);
            last = -1;
        }

        for (int i = 0; i < queues.size(); i++)
        {

            if (!queues[i].empty())
            {

                cpu = queues[i].front();
                queues[i].pop();
                level[cpu] = i;
                break;
            }
        }
        if (cpu == -1)
        {
            time++;
            continue;
        }

        for (int i = 0; i < n; i++)
        {

            if (p[i].arrival > time || p[i].remaining <= 0)
                continue;

            if (i == cpu)
                row[i][time] = '*';

            else
                row[i][time] = '.';
        }

        p[cpu].remaining--;
        time++;

        if (p[cpu].remaining == 0)
        {

            p[cpu].finish = time;
            cpu = -1;
        }
        else
        {
            last = cpu;
        }
    }
    if (showTrace)
        printTrace("FB-1", p, row, lastInstant);
    else
        printStats("FB-1", p);
}

void FB2i(vector<Process> p, int lastInstant, bool showTrace)
{

    int n = p.size();
    vector<queue<int>> queues(lastInstant + 1);
    vector<string> row(n, string(lastInstant, ' '));
    int cpu = -1;
    int time = 0;
    vector<int> level(n, 0);
    vector<bool> added(n, false);

    while (time < lastInstant)
    {

        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival == time && !added[i])
            {
                queues[0].push(i);
                added[i] = true;
            }
        }

        cpu = -1;

        for (int i = 0; i < queues.size(); i++)
        {
            if (!queues[i].empty())
            {
                cpu = queues[i].front();
                queues[i].pop();
                break;
            }
        }

        if (cpu == -1)
        {
            time++;
            continue;
        }

        int currentLevel = level[cpu];
        int quantum = 1 << currentLevel;

        for (int i = 0; i < quantum && time < lastInstant; i++)
        {

            for (int j = 0; j < n; j++)
            {
                if (p[j].arrival > time || p[j].remaining <= 0)
                    continue;

                if (j == cpu)
                    row[j][time] = '*';
                else
                    row[j][time] = '.';
            }

            p[cpu].remaining--;
            time++;

            for (int j = 0; j < n; j++)
            {
                if (p[j].arrival == time && !added[j])
                {
                    queues[0].push(j);
                    added[j] = true;
                }
            }

            if (p[cpu].remaining == 0)
                break;
        }

        if (p[cpu].remaining == 0)
        {
            p[cpu].finish = time;
        }
        else
        {
            bool waiting = false;
            for (int i = 0; i < queues.size(); i++)
            {
                if (!queues[i].empty())
                {
                    waiting = true;
                    break;
                }
            }

            if (waiting)
                level[cpu]++;

            queues[level[cpu]].push(cpu);
        }
    }

    if (showTrace)
        printTrace("FB-2i", p, row, lastInstant);
    else
        printStats("FB-2i", p);
}