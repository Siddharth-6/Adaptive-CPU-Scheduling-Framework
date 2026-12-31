#include "DecisionRecorder.h"

DecisionRecorder::DecisionRecorder()
{
    file.open("pairwise_dataset.csv");

    file
        << "remainingA,"
        << "waitingA,"
        << "priorityA,"
        << "ageA,"
        << "burstA,"
        << "arrivalA,"
        << "remainingB,"
        << "waitingB,"
        << "priorityB,"
        << "ageB,"
        << "burstB,"
        << "arrivalB,"
        << "A_is_better\n";
}

DecisionRecorder::~DecisionRecorder()
{
    if(file.is_open())
        file.close();
}

void DecisionRecorder::recordDecision(
    int,
    const std::vector<Process*>& candidates,
    Process* chosen)
{
    for(Process* p : candidates)
    {
        if(p == chosen)
            continue;

        // Positive example: the chosen process is A.
        file
            << chosen->remaining << ","
            << chosen->waitingTime << ","
            << chosen->priority << ","
            << chosen->age << ","
            << chosen->burst << ","
            << chosen->arrival << ","
            << p->remaining << ","
            << p->waitingTime << ","
            << p->priority << ","
            << p->age << ","
            << p->burst << ","
            << p->arrival << ","
            << 1 << "\n";

        // Negative example: the other process is A.
        file
            << p->remaining << ","
            << p->waitingTime << ","
            << p->priority << ","
            << p->age << ","
            << p->burst << ","
            << p->arrival << ","
            << chosen->remaining << ","
            << chosen->waitingTime << ","
            << chosen->priority << ","
            << chosen->age << ","
            << chosen->burst << ","
            << chosen->arrival << ","
            << 0 << "\n";
    }
}