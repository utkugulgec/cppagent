#include <iostream>
#include <thread>

#include "metrics.h"
#include "httplib.h"
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
/*void metricsLoop()
{
    CpuMetrics cpu;
    MemoryMetrics mem;

    while (true) {
        g_metrics.cpu = cpu.update();
        g_metrics.memory = mem.update();

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}*/

void send_metrics(double cpu, double mem)
{
    json payload;
    payload["agent_id"] = AGENT_ID;
    payload["cpu"] = cpu;
    payload["mem"] = mem;

    std::string jsonStr = payload.dump();

    CURL* curl = curl_easy_init();
    if (curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL.c_str());
        curl_easy_setopt(curl, CURLOPT_POST, 1);

        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonStr.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, jsonStr.size());

        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK)
        {
            printf("Failed to send metrics: %s\n", curl_easy_strerror(res));
        }

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
}

int main()
{
    CpuMetrics cpu;
    MemoryMetrics mem;

    while (true)
    {
        send_metrics(cpu.update(), mem.update());

        sleep(2);  // push interval
    }
}

/*int main()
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
}*/