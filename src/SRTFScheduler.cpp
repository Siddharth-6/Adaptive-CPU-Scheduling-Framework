#include "SRTFScheduler.h"
#include "Process.h"

bool SRTFScheduler::Compare::operator()(Process* a, Process* b) const
{
    return a->remaining > b->remaining;
}

void SRTFScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* SRTFScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* p = readyQueue.top();
    readyQueue.pop();
    return p;
}

bool SRTFScheduler::empty() const
{
    return readyQueue.empty();
}

bool SRTFScheduler::shouldPreempt(Process* running, Process* candidate)
{
    if (running == nullptr)
        return true;

    return candidate->remaining < running->remaining;
}

int SRTFScheduler::getTimeQuantum() const
{
    return -1;
}