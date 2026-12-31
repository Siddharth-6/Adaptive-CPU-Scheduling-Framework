#include "Benchmark.h"
#include "Simulator.h"
#include "SimulationResult.h"
#include "CSVExporter.h"

#include <iostream>
#include <iomanip>

using namespace std;

static CSVExporter exporter("benchmark.csv");

void Benchmark::run(
    const string& name,
    Scheduler& scheduler,
    vector<Process> processes)
{
    Simulator simulator(false);

    SimulationResult result =
        simulator.run(processes, scheduler);

    cout << left
         << setw(15) << name
         << setw(15) << result.averageWaitingTime
         << setw(18) << result.averageTurnaroundTime
         << setw(12) << result.cpuUtilization
         << setw(18) << result.contextSwitches
         << setw(15) << result.maxWaitingTime
         << '\n';

    exporter.writeResult(name, result);
}