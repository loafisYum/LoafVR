#pragma once
#include "vr_controller.h"
#include <openvr.h>

class SteamVRWrapper {
public:
    bool init();
    void update(VRController& controller);
private:
    vr::IVRSystem* vrSystem = nullptr;
};