#pragma once

#include <queue>
#include <vector>
#include "Scheduler.h"

class PriorityScheduler : public Scheduler
{
public:
    void push(Process* process) override;
    Process* pop() override;
    bool empty() const override;
    bool shouldPreempt(Process* running, Process* candidate) override;
    int getTimeQuantum() const override;

private:
    struct Compare { bool operator()(Process* a, Process* b) const; };
    std::priority_queue<Process*, std::vector<Process*>, Compare> readyQueue;
};
