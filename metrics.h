//
// Created by utku on 21.11.2025.
//

#ifndef AGENT_METRICS_H
#define AGENT_METRICS_H

#pragma once
#include <string>
#include <string>
#include <fstream>
#include "json.hpp"
#include <curl/curl.h>
#include <iostream>
#include <sstream>

using json = nlohmann::json;


const std::string SERVER_URL = "http://127.0.0.1:5000/ingest";
const std::string AGENT_ID = "machine-01";

struct Metrics {
    double cpu{};
    double memory{};
    //double disk{};
    //int processes{};
    //long uptime{};
};

extern Metrics g_metrics;

class CpuMetrics
{
public:
    double update();

private:
    // previous CPU values (persist across calls)
    uint64_t prevUser{};
    uint64_t prevNice{};
    uint64_t prevSystem{};
    uint64_t prevIdle{};
    uint64_t prevIowait{};
    uint64_t prevIrq{};
    uint64_t prevSoftirq{};
    uint64_t prevSteal{};

    bool firstRead{true};  // handle the initial call
};

class MemoryMetrics
{
    public:
        double update();
};

std::string toJson();  // TODO: implement JSON serialization
Metrics collectMetrics();  // TODO: implement metric collection

#endif //AGENT_METRICS_H