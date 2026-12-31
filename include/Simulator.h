#pragma once

#include <vector>

#include "Process.h"
#include "Scheduler.h"
#include "SimulationResult.h"

class Simulator
{
public:
    explicit Simulator(bool verbose = true);

    SimulationResult run(std::vector<Process>& processes, Scheduler& scheduler);

private:
    bool verbose;
    int currentTime = 0;
};
