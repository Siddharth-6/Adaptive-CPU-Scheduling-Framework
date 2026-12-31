#pragma once

#include <fstream>
#include <vector>
#include "Process.h"

class DecisionRecorder
{
public:
    DecisionRecorder();
    ~DecisionRecorder();
    void recordDecision(int currentTime, const std::vector<Process*>& candidates, Process* chosen);

private:
    std::ofstream file;
};
