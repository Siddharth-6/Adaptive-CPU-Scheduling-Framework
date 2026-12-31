# Adaptive CPU Scheduling Framework

A modular C++17 CPU-scheduling simulator for comparing classical scheduling policies, experimenting with score-based scheduling, and generating data for a Python machine-learning workflow.

## Overview

The simulator models processes with arrival time, burst time, remaining time, priority, waiting time, and age. It executes workloads and reports scheduling metrics so that different policies can be compared under generated workloads.

Implemented scheduling policies in the supplied source:

- **FCFS** — first-come, first-served, implemented by `FIFOQueueScheduler`.
- **SJF** — non-preemptive shortest-job-first.
- **SRTF** — shortest-remaining-time-first, with arrival-triggered preemption.
- **Priority** — priority-queue scheduling.
- **Round Robin** — FIFO scheduling with a configurable time quantum (the demo uses 2).
- **Score-based scheduler** — selects and compares processes using remaining time, priority, waiting time, and age (`MLScheduler`).
- **Weighted scheduler** — exposes configurable weights for those process attributes (`WeightedScheduler`).

The simulator also records execution data, creates pairwise scheduling examples, and exports benchmark results to CSV.

> **ML integration note:** `python/train.py` trains a Random Forest classifier from `pairwise_dataset.csv` and saves a serialized model. The current C++ `MLScheduler` implementation uses a hand-written scoring function; it does not load or invoke that serialized Random Forest model. The Python model-training pipeline and the C++ score-based scheduler are therefore separate components in the current codebase.

## Repository layout

```text
.
├── CMakeLists.txt
├── include/                 # Process, scheduler, simulator and utility interfaces
├── src/                     # C++ implementations and demo entry point
├── python/
│   ├── train.py             # Random Forest training and evaluation
│   └── visualize.py         # Benchmark plotting
├── workloads/
│   └── sample.txt           # Small example workload
├── benchmark.csv            # Example benchmark output
└── requirements.txt         # Python dependencies
```

Generated datasets, executables, object files, plots, and serialized model binaries are not tracked. The simulator can regenerate the CSV datasets; the visualization script regenerates the plots; and the training script regenerates the model.

## Requirements

- CMake 3.16 or newer
- A C++17-compatible compiler (GCC, Clang, or MSVC)
- Python 3.9+ for the ML and plotting scripts
- Python packages: `pandas`, `scikit-learn`, `joblib`, and `matplotlib`

Install the Python dependencies:

```bash
python -m pip install -r requirements.txt
```

## Build and run the C++ simulator

From the repository root:

```bash
cmake -S . -B build
cmake --build build --config Release
```

Run the executable:

```bash
# Linux / macOS
./build/SmartSched

# Windows (multi-config generators)
.\\build\\Release\\SmartSched.exe
```

The demo generates workloads of 10, 50, 100, 500, and 1,000 processes and prints average waiting time, average turnaround time, CPU utilization, context switches, and maximum waiting time for each configured scheduler.

The benchmark/export code writes `benchmark.csv` in the process working directory. The simulator also records per-step execution data in `training_data.csv`; the decision recorder writes pairwise examples to `pairwise_dataset.csv`. These are generated outputs and are ignored by Git so they do not accidentally add large, machine-specific datasets to commits.

## Train the Python classifier

Run the C++ simulator first to generate `pairwise_dataset.csv`. Then run:

```bash
python python/train.py
```

The training script separates `A_is_better` as the target, performs a stratified 80/20 train/test split (random state 42), fits a 300-estimator `RandomForestClassifier`, and prints accuracy, a classification report, a confusion matrix, and feature importances. The serialized model is saved as `python/pairwise_scheduler.pkl` and is ignored by Git.

To use the trained model from the C++ simulator, an inference interface still needs to be implemented; that connection is not present in the current source.

## Generate benchmark plots

`python/visualize.py` reads `benchmark.csv` from the repository root and writes three plots into `python/`:

```bash
python python/visualize.py
```

The plots cover average waiting time, average turnaround time, and context switches. The script expects the CSV columns produced by the benchmark exporter.

## Workload format

`workloads/sample.txt` uses one process per line, with four whitespace-separated integer fields:

```text
<PID> <arrival_time> <burst_time> <priority>
```

For example:

```text
1 0 5 2
2 1 3 1
3 3 6 3
```

## Metrics

| Metric | Meaning |
|---|---|
| Average waiting time | Mean time processes spend waiting in the ready state |
| Average turnaround time | Mean completion time minus arrival time |
| CPU utilization | Percentage of simulated time spent executing a process |
| Context switches | Number of scheduler transitions counted by the simulator |
| Maximum waiting time | Largest waiting time among the completed processes |

## Current scope and next steps

This repository provides a simulation and experimentation foundation. Potential next steps include wiring the trained classifier into C++ inference, making workload generation reproducible with configurable random seeds, adding automated unit tests, and evaluating policies across repeated workload seeds with aggregate statistics.

## License

No license file is currently included. Add a `LICENSE` file before redistributing or reusing this project under an explicit open-source license.
