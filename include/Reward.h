#pragma once

struct Reward
{
    double averageWaitingTime = 0;
    double averageTurnaroundTime = 0;
    int contextSwitches = 0;
    double fairness = 0;
    double score = 0;
};
