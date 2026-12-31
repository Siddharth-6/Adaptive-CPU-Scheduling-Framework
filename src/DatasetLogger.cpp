#include "DatasetLogger.h"

DatasetLogger::DatasetLogger()
{
    file.open("scheduling_dataset.csv");

    file
        << "time,"
        << "pid,"
        << "remaining,"
        << "waiting,"
        << "priority,"
        << "age,"
        << "burst,"
        << "chosen\n";
}

void DatasetLogger::logDecision(
    int time,
    const std::vector<Process*>& candidates,
    Process* chosen)
{
    for(Process* p : candidates)
    {
        file
            << time << ","
            << p->pid << ","
            << p->remaining << ","
            << p->waitingTime << ","
            << p->priority << ","
            << p->age << ","
            << p->burst << ",";

        file << (p == chosen ? 1 : 0);
        file << "\n";
    }
}