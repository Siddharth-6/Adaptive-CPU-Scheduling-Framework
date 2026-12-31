#include "Process.h"

Process::Process(int pid, int arrival, int burst, int priority)
    : pid(pid),
      arrival(arrival),
      burst(burst),
      remaining(burst),
      priority(priority)
{
}