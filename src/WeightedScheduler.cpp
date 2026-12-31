#include "WeightedScheduler.h"
#include "Process.h"

WeightedScheduler::Compare::Compare(double rw, double ww, double pw, double aw)
    : remainingWeight(rw),
      waitingWeight(ww),
      priorityWeight(pw),
      ageWeight(aw)
{
}

double WeightedScheduler::Compare::score(Process* p) const
{
    return remainingWeight * p->remaining
         + waitingWeight * p->waitingTime
         + priorityWeight * p->priority
         + ageWeight * p->age;
}

bool WeightedScheduler::Compare::operator()(Process* a, Process* b) const
{
    return score(a) > score(b);
}

WeightedScheduler::WeightedScheduler(double rw, double ww, double pw, double aw)
    : comparator(rw, ww, pw, aw),
      readyQueue(comparator)
{
}

void WeightedScheduler::push(Process* process)
{
    readyQueue.push(process);
}

Process* WeightedScheduler::pop()
{
    if (readyQueue.empty())
        return nullptr;

    Process* p = readyQueue.top();
    readyQueue.pop();
    return p;
}

bool WeightedScheduler::empty() const
{
    return readyQueue.empty();
}

bool WeightedScheduler::shouldPreempt(Process* running, Process* candidate)
{
    return comparator.score(candidate) < comparator.score(running);
}

int WeightedScheduler::getTimeQuantum() const
{
    return -1;
}