#pragma once
#include <openvr.h>

class HertzManager {
public:
    HertzManager(vr::IVRSystem* system);
    int getMaxHertz();
    int clampHertz(int hz);
    void setHertz(int hz);

private:
    vr::IVRSystem* vrSystem;
    void ensureFFmpeg();
};