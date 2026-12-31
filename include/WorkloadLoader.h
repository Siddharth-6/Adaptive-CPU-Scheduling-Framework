#pragma once

#include <string>
#include <vector>
#include "Process.h"

class WorkloadLoader
{
public:
    std::vector<Process> load(const std::string& filename);
};
