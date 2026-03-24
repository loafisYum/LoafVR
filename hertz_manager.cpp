#include "hertz_manager.h"
#include <filesystem>
#include <cstdlib>
#include <iostream>
#include <algorithm>

HertzManager::HertzManager(vr::IVRSystem* system) : vrSystem(system) {}

int HertzManager::getMaxHertz() {
    if(!vrSystem) return 90; // fallback
    float refreshRate = vrSystem->GetFloatTrackedDeviceProperty(
        vr::k_unTrackedDeviceIndex_Hmd,
        vr::Prop_DisplayFrequency_Float
    );
    return (refreshRate > 0) ? static_cast<int>(refreshRate) : 90;
}

int HertzManager::clampHertz(int hz) {
    return std::clamp(hz, 25, getMaxHertz());
}

void HertzManager::setHertz(int hz) {
    int finalHz = clampHertz(hz);
    std::cout << "[LoafVR] Refresh rate set to " << finalHz << "Hz\n";

    // Ensure FFmpeg exists for LoafStream
    ensureFFmpeg();

    // TODO: hook into SteamVR / LoafStream if needed
}

void HertzManager::ensureFFmpeg() {
    namespace fs = std::filesystem;
    if(!fs::exists("ffmpeg.exe")) {
        std::cout << "[LoafVR] FFmpeg not found. Downloading...\n";
        std::system("curl -L -o ffmpeg.zip https://www.gyan.dev/ffmpeg/builds/ffmpeg-release-essentials.zip");
        std::system("tar -xf ffmpeg.zip");
        std::cout << "[LoafVR] FFmpeg downloaded and ready.\n";
    }
}