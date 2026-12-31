#include "CSVExporter.h"

CSVExporter::CSVExporter(const std::string& filename)
{
    file.open(filename);
    writeHeader();
}

void CSVExporter::writeHeader()
{
    file
        << "Algorithm,"
        << "AverageWaiting,"
        << "AverageTurnaround,"
        << "CPUUtilization,"
        << "ContextSwitches,"
        << "MaxWaiting\n";
}

void CSVExporter::writeResult(
    const std::string& algorithm,
    const SimulationResult& result)
{
    file
        << algorithm << ","
        << result.averageWaitingTime << ","
        << result.averageTurnaroundTime << ","
        << result.cpuUtilization << ","
        << result.contextSwitches << ","
        << result.maxWaitingTime
        << "\n";
}