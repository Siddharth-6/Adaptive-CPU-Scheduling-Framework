#include <algorithm>
#include <iostream>
#include "Simulator.h"
#include "Logger.h"
#include "DecisionRecorder.h"

using namespace std;

Simulator::Simulator(bool verbose)
    : verbose(verbose)
{
}

SimulationResult Simulator::run(vector<Process>& processes, Scheduler& scheduler)
{
    SimulationResult result;

    stable_sort(processes.begin(), processes.end(),
                [](const Process& a, const Process& b)
                { return a.arrival < b.arrival; });

    Process* running = nullptr;
    Logger logger;
    DecisionRecorder recorder;
    vector<Process*> readyProcesses;

    int executedTime = 0;
    int finished = 0;
    currentTime = 0;
    size_t arrivalIndex = 0;

    while (finished < static_cast<int>(processes.size()))
    {
        if (running == nullptr && scheduler.empty() &&
            arrivalIndex < processes.size())
        {
            currentTime = processes[arrivalIndex].arrival;
        }

        // Admit all processes arriving at the current simulation time.
        while (arrivalIndex < processes.size() &&
               processes[arrivalIndex].arrival == currentTime)
        {
            Process* newProcess = &processes[arrivalIndex];
            scheduler.push(newProcess);
            readyProcesses.push_back(newProcess);

            if (running != nullptr)
            {
                Process* candidate = scheduler.pop();
                if (scheduler.shouldPreempt(running, candidate))
                {
                    scheduler.push(running);
                    readyProcesses.push_back(running);
                    readyProcesses.erase(
                        remove(readyProcesses.begin(), readyProcesses.end(), candidate),
                        readyProcesses.end());

                    ++result.contextSwitches;
                    running = candidate;
                }
                else
                {
                    scheduler.push(candidate);
                }
            }
            ++arrivalIndex;
        }

        // Dispatch the next process whenever the CPU is idle.
        if (running == nullptr && !scheduler.empty())
        {
            Process* next = scheduler.pop();
            readyProcesses.erase(
                remove(readyProcesses.begin(), readyProcesses.end(), next),
                readyProcesses.end());
            running = next;

            vector<Process*> snapshot = readyProcesses;
            snapshot.push_back(running);
            recorder.recordDecision(currentTime, snapshot, running);

            if (running->startTime == -1)
                running->startTime = currentTime;

            if (verbose)
                cout << "Time " << currentTime << " : P"
                     << running->pid << " started\n";
        }

        // Execute one time unit and update waiting/age counters.
        if (running != nullptr)
        {
            logger.log(currentTime, *running);

            for (Process& p : processes)
            {
                if (p.remaining == 0 || p.arrival > currentTime)
                    continue;

                ++p.age;
                if (&p != running)
                    ++p.waitingTime;
            }

            --running->remaining;
            ++executedTime;
            ++result.busyTime;

            if (running->remaining == 0)
            {
                running->finishTime = currentTime + 1;
                if (verbose)
                    cout << "Time " << currentTime + 1 << " : P"
                         << running->pid << " finished\n";

                running = nullptr;
                ++finished;
                executedTime = 0;
            }
            else if (scheduler.getTimeQuantum() != -1 &&
                     executedTime == scheduler.getTimeQuantum())
            {
                scheduler.push(running);
                readyProcesses.push_back(running);
                ++result.contextSwitches;
                running = nullptr;
                executedTime = 0;
            }
        }

        ++currentTime;
    }

    double totalWaiting = 0;
    double totalTurnaround = 0;
    for (const Process& p : processes)
    {
        const int turnaround = p.finishTime - p.arrival;
        const int waiting = turnaround - p.burst;
        totalWaiting += waiting;
        totalTurnaround += turnaround;
        result.maxWaitingTime = max(result.maxWaitingTime, waiting);

        if (verbose)
            cout << "P" << p.pid << " WT=" << waiting
                 << " TAT=" << turnaround << '\n';
    }

    if (!processes.empty())
    {
        result.averageWaitingTime = totalWaiting / processes.size();
        result.averageTurnaroundTime = totalTurnaround / processes.size();
    }

    result.totalTime = currentTime;
    if (result.totalTime > 0)
        result.cpuUtilization = 100.0 * result.busyTime / result.totalTime;

    if (verbose)
    {
        cout << "\nAverage Waiting Time = "
             << result.averageWaitingTime << '\n';
        cout << "Average Turnaround Time = "
             << result.averageTurnaroundTime << '\n';
    }

    return result;
}