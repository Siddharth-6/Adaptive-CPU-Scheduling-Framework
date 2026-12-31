#include "SJFScheduler.h"
#include "Process.h"

bool SJFScheduler::Compare::operator()(Process* a, Process* b) const
{
    return a->burst > b->burst;
}

void SJFScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* SJFScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* p = readyQueue.top();
    readyQueue.pop();
    return p;
}

bool SJFScheduler::empty() const
{
    return readyQueue.empty();
}

bool SJFScheduler::shouldPreempt(Process*, Process*)
{
    return false;
}

int SJFScheduler::getTimeQuantum() const
{
    return -1;
}