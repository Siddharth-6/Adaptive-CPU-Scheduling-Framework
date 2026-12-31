#include "Logger.h"

Logger::Logger()
{
    file.open("training_data.csv");

    file
        << "time,"
        << "pid,"
        << "arrival,"
        << "burst,"
        << "remaining,"
        << "priority\n";
}

void Logger::log(int currentTime, const Process& process)
{
    file
        << currentTime << ","
        << process.pid << ","
        << process.arrival << ","
        << process.burst << ","
        << process.remaining << ","
        << process.priority
        << '\n';
}

Logger::~Logger()
{
    file.close();
}