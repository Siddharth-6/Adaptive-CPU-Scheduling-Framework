#pragma once

struct SimulationResult
{
    double averageWaitingTime = 0;
    double averageTurnaroundTime = 0;
    double cpuUtilization = 0;
    int contextSwitches = 0;
    int maxWaitingTime = 0;
    int totalTime = 0;
    int busyTime = 0;
};
