#pragma once

class Process;

class Scheduler
{
public:
    virtual ~Scheduler() = default;

    virtual void push(Process* process) = 0;
    virtual Process* pop() = 0;
    virtual bool empty() const = 0;

    virtual bool shouldPreempt(Process* running, Process* candidate) = 0;
    virtual int getTimeQuantum() const = 0;
};
