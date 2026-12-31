cmake_minimum_required(VERSION 3.16)
project(AdaptiveCPUSchedulingFramework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SmartSched
    src/main.cpp
    src/Process.cpp
    src/WorkloadLoader.cpp
    src/WorkloadGenerator.cpp
    src/Simulator.cpp
    src/FIFOQueueScheduler.cpp
    src/SJFScheduler.cpp
    src/SRTFScheduler.cpp
    src/PriorityScheduler.cpp
    src/RoundRobinScheduler.cpp
    src/MLScheduler.cpp
    src/WeightedScheduler.cpp
    src/Logger.cpp
    src/DecisionRecorder.cpp
    src/DatasetLogger.cpp
    src/CSVExporter.cpp
    src/Benchmark.cpp
)

target_include_directories(SmartSched PRIVATE include)
