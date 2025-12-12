//
// Created by utku on 21.11.2025.
//
#include "metrics.h"
#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>

Metrics g_metrics{};

Metrics collectMetrics()
{
    Metrics metrics;
    metrics.cpu = CpuMetrics().update();
    metrics.memory = MemoryMetrics().update();
    return metrics;
}

std::string toJson() {
    return "{ \"cpu\": " + std::to_string(g_metrics.cpu) +
           ", \"memory\": " + std::to_string(g_metrics.memory) +
           " }";
}

double CpuMetrics::update()
{
    std::ifstream cpuInfoFile("/proc/stat");
    std::string cpu_label;
    uint64_t user, nice, system, idle, iowait, irq, softirq, steal;
    std::string line;
    double cpu;

    if (!cpuInfoFile.is_open())
    {
        std::cerr << "Failed to open /proc/stat\n" << std::endl;
        return -1;
    }
    std::getline(cpuInfoFile, line);
    std::istringstream iss(line);
    iss >> cpu_label
        >> user >> nice >> system >> idle
        >> iowait >> irq >> softirq >> steal;

    if (firstRead) {
        // store them but return 0% or skip CPU reporting
        prevUser = user;
        prevNice = nice;
        prevSystem = system;
        prevIdle = idle;
        prevIowait = iowait;
        prevIrq = irq;
        prevSoftirq = softirq;
        prevSteal = steal;

        firstRead = false;
        cpu = 0.0;
        return cpu;
    }
    uint64_t prevIdleTime = prevIdle + prevIowait;
    uint64_t idleTime = idle + iowait;

    uint64_t prevNonIdle = prevUser + prevNice + prevSystem + prevIrq + prevSoftirq + prevSteal;
    uint64_t nonIdle = user + nice + system + irq + softirq + steal;

    uint64_t prevTotal = prevIdleTime + prevNonIdle;
    uint64_t total = idleTime + nonIdle;

    uint64_t totald = total - prevTotal;
    uint64_t idled = idleTime - prevIdleTime;

    cpu = (100.0 * (totald - idled)) / totald;

    // update previous
    prevUser = user;
    prevNice = nice;
    prevSystem = system;
    prevIdle = idle;
    prevIowait = iowait;
    prevIrq = irq;
    prevSoftirq = softirq;
    prevSteal = steal;

    return std::round(cpu*100)/100;
}

double MemoryMetrics::update()
{
    std::ifstream memInfoFile("/proc/meminfo");
    if (!memInfoFile.is_open()) {
        std::cerr << "Failed to open /proc/meminfo\n";
        return -1;
    }

    std::string key;
    uint64_t value;
    std::string unit;

    uint64_t memTotal = 0;
    uint64_t memAvailable = 0;

    while (memInfoFile >> key >> value >> unit)
    {
        if (key == "MemTotal:") {
            memTotal = value;       // value is already numeric
        }
        else if (key == "MemAvailable:") {
            memAvailable = value;
        }

        if (memTotal && memAvailable) break;
    }

    if (memTotal == 0) return -1;

    double used = memTotal - memAvailable;
    double percent = (used / memTotal) * 100.0;

    return std::round(percent*100)/100;
}
