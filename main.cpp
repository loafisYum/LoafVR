#include "pico_spoof.h"
#include "vr_controller.h"
#include "hertz_manager.h"
#include "smoothing.h"
#include "steamvr_wrapper.h"
#include "loafstream.h"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <thread>
#include <chrono>
#pragma comment(lib, "ws2_32.lib")

// Auto-detect Pico IP via UDP broadcast (works for Wi-Fi or USB tether)
std::string detectPicoIP() {
    WSADATA wsaData;
    if(WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        std::cerr << "[LoafVR] Winsock init failed\n";
        return "127.0.0.1";
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    if(sock == INVALID_SOCKET) return "127.0.0.1";

    sockaddr_in broadcastAddr{};
    broadcastAddr.sin_family = AF_INET;
    broadcastAddr.sin_port = htons(12345); // Pico Connect discovery port
    broadcastAddr.sin_addr.s_addr = INADDR_BROADCAST;

    const char* msg = "LoafVR_DISCOVER";
    sendto(sock, msg, (int)strlen(msg), 0, (sockaddr*)&broadcastAddr, sizeof(broadcastAddr));

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(sock, &readfds);

    timeval timeout{};
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    std::string picoIP = "127.0.0.1"; // fallback
    if(select(0, &readfds, nullptr, nullptr, &timeout) > 0) {
        sockaddr_in from{};
        int fromlen = sizeof(from);
        char buf[256];
        int n = recvfrom(sock, buf, 255, 0, (sockaddr*)&from, &fromlen);
        if(n > 0) {
            buf[n] = 0;
            picoIP = inet_ntoa(from.sin_addr);
            std::cout << "[LoafVR] Pico detected at " << picoIP << std::endl;
        }
    }

    closesocket(sock);
    WSACleanup();
    return picoIP;
}

int main() {
    std::cout << "[LoafVR] Starting LoafVR Plug-and-Play...\n";

    // 1️⃣ Pico Connect spoof
    PicoSpoof spoof;
    spoof.start();

    // 2️⃣ Initialize SteamVR
    SteamVRWrapper steamvr;
    if(!steamvr.init()) {
        std::cerr << "[LoafVR] SteamVR init failed. Exiting.\n";
        return -1;
    }

    // 3️⃣ Controller + smoothing
    VRController controller;
    MotionSmoothing smooth;

    // 4️⃣ Dynamic Hertz manager
    HertzManager hertz(steamvr.getVRSystem());
    hertz.setHertz(hertz.getMaxHertz());

    // 5️⃣ Auto-detect Pico IP
    std::string picoIP = detectPicoIP();
    int picoPort = 8080;

    // 6️⃣ Start video streaming
    LoafStream streamer(picoIP, picoPort);
    streamer.start();

    std::cout << "[LoafVR] LoafVR running! Put on your headset.\n";

    // 7️⃣ Main VR loop
    while(true) {
        // Update SteamVR input + controller prediction
        steamvr.update(controller);

        // Sleep ~11ms to maintain ~90Hz loop
        std::this_thread::sleep_for(std::chrono::milliseconds(11));
    }

    // 8️⃣ Cleanup (never reached in infinite loop, but good practice)
    streamer.stop();
    return 0;
}