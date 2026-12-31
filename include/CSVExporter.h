#pragma once

#include <fstream>
#include <string>

#include "SimulationResult.h"

class CSVExporter
{
public:
    explicit CSVExporter(const std::string& filename);
    void writeHeader();
    void writeResult(const std::string& algorithm, const SimulationResult& result);

private:
    std::ofstream file;
};
