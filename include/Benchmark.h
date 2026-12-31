#pragma once

#include <string>
#include <vector>

#include "Process.h"
#include "Scheduler.h"

class Benchmark
{
public:
    void run(const std::string& name, Scheduler& scheduler, std::vector<Process> processes);
};
