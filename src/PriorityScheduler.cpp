#include "PriorityScheduler.h"
#include "Process.h"

bool PriorityScheduler::Compare::operator()(Process* a, Process* b) const
{
    return a->priority > b->priority;
}

void PriorityScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* PriorityScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* p = readyQueue.top();
    readyQueue.pop();
    return p;
}

bool PriorityScheduler::empty() const
{
    return readyQueue.empty();
}

bool PriorityScheduler::shouldPreempt(Process*, Process*)
{
    return false;
}

int PriorityScheduler::getTimeQuantum() const
{
    return -1;
}