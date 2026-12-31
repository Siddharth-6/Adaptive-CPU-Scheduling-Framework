#pragma once

#include <fstream>
#include "Process.h"

class Logger
{
public:
    Logger();
    void log(int currentTime, const Process& process);
    ~Logger();

private:
    std::ofstream file;
};
