#include "FIFOQueueScheduler.h"

void FIFOQueueScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* FIFOQueueScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* process = readyQueue.front();
    readyQueue.pop();
    return process;
}

bool FIFOQueueScheduler::empty() const
{
    return readyQueue.empty();
}

bool FIFOQueueScheduler::shouldPreempt(Process*, Process*)
{
    return false;
}

int FIFOQueueScheduler::getTimeQuantum() const
{
    return -1;
}