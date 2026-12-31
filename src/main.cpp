#include <iostream>
#include <iomanip>

#include "WorkloadGenerator.h"
#include "FIFOQueueScheduler.h"
#include "SJFScheduler.h"
#include "SRTFScheduler.h"
#include "PriorityScheduler.h"
#include "MLScheduler.h"
#include "RoundRobinScheduler.h"
#include "Benchmark.h"

using namespace std;

int main()
{
    WorkloadGenerator generator;
    const std::vector<int> workloadSizes = {10, 50, 100, 500, 1000};
    Benchmark benchmark;

    for (int n : workloadSizes)
    {
        cout << "\n=====================================\n";
        cout << "Processes : " << n << '\n';
        cout << "=====================================\n";

        auto processes = generator.generate(n, n / 2, 20, 5);

        FIFOQueueScheduler fcfs;
        SJFScheduler sjf;
        SRTFScheduler srtf;
        PriorityScheduler priority;
        RoundRobinScheduler rr(2);
        MLScheduler ml;

        cout << left
             << setw(15) << "Algorithm"
             << setw(15) << "Avg WT"
             << setw(18) << "Avg TAT"
             << setw(12) << "CPU %"
             << setw(18) << "Context Sw"
             << setw(15) << "Max WT"
             << '\n';
        cout << string(93, '-') << '\n';

        benchmark.run("FCFS", fcfs, processes);
        benchmark.run("SJF", sjf, processes);
        benchmark.run("SRTF", srtf, processes);
        benchmark.run("Priority", priority, processes);
        benchmark.run("RR", rr, processes);
        benchmark.run("ML", ml, processes);
    }

    return 0;
}