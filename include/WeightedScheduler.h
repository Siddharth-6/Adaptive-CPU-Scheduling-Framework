#pragma once

#include <queue>
#include <vector>
#include "Scheduler.h"

class WeightedScheduler : public Scheduler
{
public:
    WeightedScheduler(double remainingWeight = 0.45,
                      double waitingWeight = -0.25,
                      double priorityWeight = 0.30,
                      double ageWeight = -0.10);

    void push(Process* process) override;
    Process* pop() override;
    bool empty() const override;
    bool shouldPreempt(Process* running, Process* candidate) override;
    int getTimeQuantum() const override;

private:
    struct Compare
    {
        Compare(double rw, double ww, double pw, double aw);
        double remainingWeight, waitingWeight, priorityWeight, ageWeight;
        double score(Process* p) const;
        bool operator()(Process* a, Process* b) const;
    };

    Compare comparator;
    std::priority_queue<Process*, std::vector<Process*>, Compare> readyQueue;
};
