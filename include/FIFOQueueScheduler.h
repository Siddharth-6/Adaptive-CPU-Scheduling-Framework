#pragma once

#include <queue>
#include "Scheduler.h"

class FIFOQueueScheduler : public Scheduler
{
public:
    void push(Process* process) override;
    Process* pop() override;
    bool empty() const override;
    bool shouldPreempt(Process* running, Process* candidate) override;
    int getTimeQuantum() const override;

private:
    std::queue<Process*> readyQueue;
};
