#include "loafstream.h"
#include <iostream>
#include <cstdlib>

LoafStream::LoafStream(const std::string& host_, int port_)
    : host(host_), port(port_), running(false) {}

LoafStream::~LoafStream() {
    stop();
}

void LoafStream::start() {
    if (running) return;
    running = true;
    streamThread = std::thread(&LoafStream::streamingLoop, this);
}

void LoafStream::stop() {
    if (!running) return;
    running = false;
    if(streamThread.joinable()) streamThread.join();
}

void LoafStream::streamingLoop() {
    std::cout << "[LoafStream] Starting video streaming to " << host << ":" << port << std::endl;

    // Example: Using FFmpeg to capture screen + encode + send via TCP
    // Make sure FFmpeg is in your PATH
    // This command captures primary screen at 90Hz (or max) and streams it
    std::string cmd = 
        "ffmpeg -f gdigrab -framerate 90 -i desktop "
        "-pix_fmt yuv420p -vcodec libx264 -preset ultrafast -tune zerolatency "
        "-f mpegts tcp://" + host + ":" + std::to_string(port);

    std::cout << "[LoafStream] Running command: " << cmd << std::endl;
    std::system(cmd.c_str());

    std::cout << "[LoafStream] Streaming stopped." << std::endl;
}