#include "WorkloadLoader.h"

#include <fstream>

std::vector<Process> WorkloadLoader::load(const std::string& filename)
{
    std::ifstream fin(filename);
    std::vector<Process> processes;

    int pid;
    int arrival;
    int burst;
    int priority;

    while (fin >> pid >> arrival >> burst >> priority)
    {
        processes.emplace_back(pid, arrival, burst, priority);
    }

    return processes;
}