#pragma once
#include <thread>
#include <atomic>
#include <string>

class LoafStream {
public:
    LoafStream(const std::string& host, int port);
    ~LoafStream();

    void start();
    void stop();
private:
    void streamingLoop();

    std::string host;
    int port;
    std::atomic<bool> running;
    std::thread streamThread;
};