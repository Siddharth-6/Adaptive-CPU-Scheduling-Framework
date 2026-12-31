#pragma once

#include <fstream>
#include <vector>
#include "Process.h"

class DatasetLogger
{
public:
    DatasetLogger();
    void logDecision(int time, const std::vector<Process*>& candidates, Process* chosen);

private:
    std::ofstream file;
};
