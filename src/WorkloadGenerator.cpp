#include "WorkloadGenerator.h"

#include <random>

std::vector<Process> WorkloadGenerator::generate(
    int processCount,
    int maxArrival,
    int maxBurst,
    int maxPriority)
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> arrivalDist(0, maxArrival);
    std::uniform_int_distribution<> burstDist(1, maxBurst);
    std::uniform_int_distribution<> priorityDist(1, maxPriority);

    std::vector<Process> processes;
    for (int i = 0; i < processCount; ++i)
    {
        processes.emplace_back(
            i + 1,
            arrivalDist(gen),
            burstDist(gen),
            priorityDist(gen));
    }

    return processes;
}