#include <iostream>
#include <thread>

#include "metrics.h"
#include "httplib.h"
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
void metricsLoop()
{
    CpuMetrics cpu;
    MemoryMetrics mem;

    while (true) {
        g_metrics.cpu = cpu.update();
        g_metrics.memory = mem.update();

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main()
{
    std::thread metricThread(metricsLoop);
    metricThread.detach();   // run it in background

    // start HTTP server
    httplib::Server svr;

    svr.Get("/metrics", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(toJson(), "application/json");
    });

    svr.listen("0.0.0.0", 8080);

    return 0;
}