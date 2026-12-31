#pragma once

class Process
{
public:
    Process(int pid, int arrival, int burst, int priority);

    int pid;
    int arrival;
    int burst;
    int remaining;
    int priority;

    int startTime = -1;
    int finishTime = -1;
    int waitingTime = 0;
    int age = 0;
};
