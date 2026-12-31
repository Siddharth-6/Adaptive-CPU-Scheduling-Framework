#pragma once

#include <vector>
#include "Process.h"

class WorkloadGenerator
{
public:
    std::vector<Process> generate(int processCount, int maxArrival, int maxBurst, int maxPriority);
};
