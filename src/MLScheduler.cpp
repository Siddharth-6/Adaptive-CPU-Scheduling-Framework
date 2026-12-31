#include "MLScheduler.h"
#include "Process.h"

namespace
{
double score(Process* p)
{
    return 0.45 * p->remaining
         + 0.30 * p->priority
         - 0.25 * p->waitingTime
         - 0.10 * p->age;
}
}

bool MLScheduler::Compare::operator()(Process* a, Process* b) const
{
    return score(a) > score(b);
}

void MLScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* MLScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* p = readyQueue.top();
    readyQueue.pop();
    return p;
}

bool MLScheduler::empty() const
{
    return readyQueue.empty();
}

bool MLScheduler::shouldPreempt(Process* running, Process* candidate)
{
    if (running == nullptr)
        return true;

    return score(candidate) < score(running);
}

int MLScheduler::getTimeQuantum() const
{
    return -1;
}