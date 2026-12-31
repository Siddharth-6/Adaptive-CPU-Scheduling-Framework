#include "RoundRobinScheduler.h"

RoundRobinScheduler::RoundRobinScheduler(int quantum)
    : quantum(quantum)
{
}

void RoundRobinScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* RoundRobinScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* process = readyQueue.front();
    readyQueue.pop();
    return process;
}

bool RoundRobinScheduler::empty() const
{
    return readyQueue.empty();
}

bool RoundRobinScheduler::shouldPreempt(Process*, Process*)
{
    // Round Robin yields only when its time quantum expires.
    return false;
}

int RoundRobinScheduler::getTimeQuantum() const
{
    return quantum;
}